// -----------------------------------------------------------------------------------
// Observatory
#include <TimeLib.h>  // from here: https://github.com/PaulStoffregen/Time

#include "Observatory.h"

#include "../lib/tasks/OnTask.h"
#include "../lib/gpioEx/GpioEx.h"
#include "../lib/watchdog/Watchdog.h"
#include "../lib/nv/Nv.h"
#include "../lib/sense/Sense.h"
#include "../lib/ethernet/webServer/WebServer.h"
#include "../lib/wifi/webServer/WebServer.h"

#include "../lib/environment/Environment.h"
using onstep::environment::environment;

#include "../libApp/relay/Relay.h"

#include "power/Power.h"
#include "lighting/Lighting.h"
#include "roof/Roof.h"
#include "safety/Safety.h"
#include "thermostat/Thermostat.h"
#include "weather/Weather.h"
#include "dome/Dome.h"

#include "../pages/Pages.h"
#include "../alpaca/Alpaca.h"

#if ASCOM_ALPACA_SERVER == ON
  AlpacaWebServer apc;
#endif

int timeZone = TIME_ZONE;
time_t startupTime = 0;

#if CONNECT_CHECK_HOURS != OFF
  #if OPERATIONAL_MODE >= WIFI_FIRST && OPERATIONAL_MODE <= WIFI_LAST
    WiFiClient connectionCheckClient;
  #elif OPERATIONAL_MODE >= ETHERNET_FIRST && OPERATIONAL_MODE <= ETHERNET_LAST
    EthernetClient connectionCheckClient;
  #endif
#endif

unsigned long msFiveMinuteCounter;
bool xBusy = false;
InitError initError = {false, false, false, false, false};

void observatoryWrapper() { observatory.poll(); }

#if TIME_LOCATION_SOURCE == GPS
  void gpsCheckWrapper() { observatory.gpsCheck(); }

  void Observatory::gpsCheck() {
    if (!gpsActive) {
      if ((long)(millis() - updateTimeoutTime) < 0) return;
      gpsActive = tls->init();
      initError.tls = !gpsActive;
      updateTimeoutTime = millis() + (gpsActive ? GPS_TIMEOUT_MINUTES*60000UL : 24UL*60UL*60UL*1000UL);
      if (!gpsActive) return;
    }

    if (tls->isReady()) {
      JulianDate jd;
      // Getting the final fix also releases the receiver's serial port.
      if (tls->get(jd)) {
        // Include the acquisition wait in uptime once GPS establishes the clock.
        if (startupTime == 0) startupTime = now() - (time_t)(millis()/1000UL);
        initError.tls = false;
        DLF("MSG: Observatory, GPS time synchronized");
        gpsActive = false;
        updateTimeoutTime = millis() + 24UL*60UL*60UL*1000UL;
        return;
      }
    }
    #if GPS_TIMEOUT_MINUTES > 0
      if ((long)(millis() - updateTimeoutTime) > 0) {
        DLF("WRN: Observatory, GPS acquisition timed out");
        tls->stop();
        initError.tls = true;
        gpsActive = false;
        updateTimeoutTime = millis() + 24UL*60UL*60UL*1000UL;
      }
    #endif
  }
#endif

void Observatory::init(const char *fwName, int fwMajor, int fwMinor, const char *fwPatch, int fwConfig) {
  sstrcpy(firmware.name, fwName);
  firmware.version.major = fwMajor;
  firmware.version.minor = fwMinor;
  sstrcpy(firmware.version.patch, fwPatch);
  firmware.version.config = fwConfig;

  // initialize NV settings
  bool success = nv().init();
  NvVolume& nvVolume = nv().volume();
  NvVolume::Status mountStatus = NvVolume::Status::NotReady;
  if (success) mountStatus = nvVolume.mount("OCS", NV_VOLUME_SIGNATURE);

  bool resetSettings = mountStatus == NvVolume::Status::Unformatted;
  #if NV_WIPE == ON
    if (mountStatus == NvVolume::Status::Ok) resetSettings = true;
  #endif

  // Reset the legacy layout on upgrade. An I/O error must not cause a format.
  if (success && resetSettings) {
    VLF("MSG: Nv, resetting OCS saved settings to defaults");
    if (nvVolume.byteCount() >= 96u) {
      const uint32_t available = nvVolume.byteCount() - 32u;
      // KV16 has a size limit; KV32 also requires 32-byte alignment.
      const uint32_t kvBytes = (available < 4096u ? available : 4096u) & ~31u;
      success = nvVolume.formatBegin("OCS", NV_VOLUME_SIGNATURE) == NvVolume::Status::Ok;
      success = success && nvVolume.formatAddPartition("KV", kvBytes);
      // The final partition extends to the device end, so reserve any remainder.
      if (available > kvBytes) success = success && nvVolume.formatAddPartition("RESERVED", 0);
      success = success && (nvVolume.formatCommit() == NvVolume::Status::Ok);
      success = success && (nvVolume.mount("OCS", NV_VOLUME_SIGNATURE) == NvVolume::Status::Ok);
    } else success = false;
  } else success = success && (mountStatus == NvVolume::Status::Ok);

  // Bind the global KV store before any subsystem reads its settings.
  success = success && (nv().kv().init(nvVolume, "KV") == KvPartition::Status::Ok);
  initError.nv = !success;
  if (success) { DLF("MSG: Nv, OCS settings partition ready"); }
  else { DLF("ERR: Nv, OCS settings initialization failed!"); }
  nv().kv().resetInitErrorFlag();

  // disable SPI devices at start up
  if (SDCARD_CS_PIN != OFF) {
    pinModeEx2(SDCARD_CS_PIN, OUTPUT, HIGH);
  }

  if (ETHERNET_CS_PIN != OFF) {
    pinModeEx2(ETHERNET_CS_PIN, OUTPUT, HIGH);
  }

  if (AUX_CS_PIN != OFF) {
    pinModeEx2(AUX_CS_PIN, OUTPUT, HIGH);
  }

  #if GPIO_DEVICE != OFF
    if (!gpio.init()) { DLF("ERR: GpioEx, initalize failed!"); }
  #endif

  // Preserve all eight observatory channel numbers, including disabled inputs.
  sense.add(SENSE1_PIN, SENSE1_INIT, SENSE1_ON_STATE, true);
  sense.add(SENSE2_PIN, SENSE2_INIT, SENSE2_ON_STATE, true);
  sense.add(SENSE3_PIN, SENSE3_INIT, SENSE3_ON_STATE, true);
  sense.add(SENSE4_PIN, SENSE4_INIT, SENSE4_ON_STATE, true);
  sense.add(SENSE5_PIN, SENSE5_INIT, SENSE5_ON_STATE, true);
  sense.add(SENSE6_PIN, SENSE6_INIT, SENSE6_ON_STATE, true);
  sense.add(SENSE7_PIN, SENSE7_INIT, SENSE7_ON_STATE, true);
  sense.add(SENSE8_PIN, SENSE8_INIT, SENSE8_ON_STATE, true);

  relay.init();

  // Restore relay state
  #if POWER_DEVICE1_RELAY != OFF && POWER_DEVICE1_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE1", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE1"); }
      if (state == 1) relay.on(POWER_DEVICE1_RELAY); else relay.off(POWER_DEVICE1_RELAY);
    }
  #endif
  #if POWER_DEVICE2_RELAY != OFF && POWER_DEVICE2_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE2", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE2"); }
      if (state == 1) relay.on(POWER_DEVICE2_RELAY); else relay.off(POWER_DEVICE2_RELAY);
    }
  #endif
  #if POWER_DEVICE3_RELAY != OFF && POWER_DEVICE3_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE3", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE3"); }
      if (state == 1) relay.on(POWER_DEVICE3_RELAY); else relay.off(POWER_DEVICE3_RELAY);
    }
  #endif
  #if POWER_DEVICE4_RELAY != OFF && POWER_DEVICE4_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE4", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE4"); }
      if (state == 1) relay.on(POWER_DEVICE4_RELAY); else relay.off(POWER_DEVICE4_RELAY);
    }
  #endif
  #if POWER_DEVICE5_RELAY != OFF && POWER_DEVICE5_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE5", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE5"); }
      if (state == 1) relay.on(POWER_DEVICE5_RELAY); else relay.off(POWER_DEVICE5_RELAY);
    }
  #endif
  #if POWER_DEVICE6_RELAY != OFF && POWER_DEVICE6_MEMORY != OFF
    {
      uint8_t state = 0;
      if (!nv().kv().getOrInit("POWER_DEVICE6", state)) { initError.nv = true; DLF("WRN: Nv, init failed for POWER_DEVICE6"); }
      if (state == 1) relay.on(POWER_DEVICE6_RELAY); else relay.off(POWER_DEVICE6_RELAY);
    }
  #endif

  #ifdef LIGHT_PRESENT
    lighting.init();
  #endif

  #ifdef ROOF_PRESENT
    roof.init();
  #endif

  #if defined(WEATHER_PRESENT) || defined(ROOF_PRESENT) || STAT_MAINS_SENSE != OFF
    safety.init();
  #endif

  environment.init();

  #ifdef THERMOSTAT_PRESENT
    thermostat.init();
  #endif

  #ifdef WEATHER_PRESENT
    weather.init();
  #endif

  #ifdef DOME_PRESENT
    dome.init();
  #endif

  // bring network servers up
  #if OPERATIONAL_MODE == WIFI
    wifiManager.init();
  #elif OPERATIONAL_MODE >= ETHERNET_FIRST && OPERATIONAL_MODE <= ETHERNET_LAST
    ethernetManager.init();
  #endif

  // ----------------------------------------------------------------------
  // initialize ethernet / wifi

  // Note: Ethernet webserver has the following defaults
  // WEB_HANDLER_COUNT_MAX  16 (changed to 200 for ASCOM Alpaca)
  // PARAMETER_COUNT_MAX    8

  #if WEB_SERVER_DEFAULT_INSTANCE == ON
    www.on("/index.htm", indexPage);
    www.on("/index-ajax-get.txt", indexAjaxGet);
    www.on("/index.txt", indexAjax);
    #if DEBUG_BUFFER == ON
      www.on("/debug.htm", debugPage);
      www.on("/debug-log.txt", debugLogPage);
    #endif

    #if WEATHER == ON && WEATHER_CHARTS == ON
      www.on("/weatherpage.htm", weatherPage);
      #if WEATHER_SKY_QUAL == ON || WEATHER_CLOUD_CVR == ON
        www.on("/skypage.htm", skyPage);
      #endif
    #endif

    if (strlen(CAMERA_WEBPAGE) > 0) {
      www.on("/camerapage.htm", cameraPage);
    }

    www.on("/", indexPage);

    www.onNotFound(handleNotFound);
    www.begin();
  #endif

  #if ASCOM_ALPACA_SERVER == ON
    apc.on("/setup", alpacaSetup);
    #if defined(WEATHER_PRESENT) || STAT_MAINS_SENSE != OFF
      apc.on("/setup/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/setup", alpacaSetupSafetyMonitor);
    #endif
    #if defined(WEATHER_PRESENT)
      apc.on("/setup/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/setup", alpacaSetupObservingConditions);
    #endif
    #if defined(LIGHT_PRESENT) || defined(POWER_PRESENT)
      apc.on("/setup/v1/switch/" ALPACA_DEVICE_NUMBER "/setup", alpacaSetupSwitch);
    #endif
    #if defined(ROOF_PRESENT) || defined(DOME_PRESENT) 
      apc.on("/setup/v1/dome/" ALPACA_DEVICE_NUMBER "/setup", alpacaSetupDome);
    #endif

    apc.on("/management/apiversions", alpacaManagementApiVersions);
    apc.on("/management/v1/description", alpacaManagementDescription);
    apc.on("/management/v1/configureddevices", alpacaManagementConfiguredDevices);

    #if defined(WEATHER_PRESENT) || STAT_MAINS_SENSE != OFF
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/action", alpacaDefaultAction);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/commandblind", alpacaMethodNotImplemented);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/commandbool", alpacaMethodNotImplemented);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/commandstring", alpacaMethodNotImplemented);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/connected", alpacaSafetyMonitorConnected);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/description", alpacaDescription);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/driverinfo", alpacaDriverInfo);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/driverversion", alpacaDriverVersion);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/interfaceversion", []() { alpacaInterfaceVersion(1); });
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/name", alpacaName);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/supportedactions", alpacaDefaultSupportedActions);
      apc.on("/api/v1/safetymonitor/" ALPACA_DEVICE_NUMBER "/issafe", alpacaSafetyMonitorIsSafe);
    #endif

    #if defined(WEATHER_PRESENT)
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/action", alpacaDefaultAction);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/commandblind", alpacaMethodNotImplemented);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/commandbool", alpacaMethodNotImplemented);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/commandstring", alpacaMethodNotImplemented);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/connected", alpacaObservingConditionsConnected);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/description", alpacaDescription);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/driverinfo", alpacaDriverInfo);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/driverversion", alpacaDriverVersion);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/interfaceversion", []() { alpacaInterfaceVersion(1); });
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/name", alpacaName);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/supportedactions", alpacaDefaultSupportedActions);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/averageperiod", alpacaObservingConditionsAveragePeriod);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/cloudcover", alpacaObservingConditionsCloudCover);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/dewpoint", alpacaObservingConditionsDewPoint);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/humidity", alpacaObservingConditionsHumidity);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/pressure", alpacaObservingConditionsPressure);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/rainrate", alpacaObservingConditionsRainRate);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/skybrightness", alpacaObservingConditionsSkyBrightness);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/skyquality", alpacaObservingConditionsSkyQuality);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/skytemperature", alpacaObservingConditionsSkyTemperature);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/starfwhm", alpacaObservingConditionsStarFwhm);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/temperature", alpacaObservingConditionsTemperature);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/winddirection", alpacaObservingConditionsWindDirection);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/windgust", alpacaObservingConditionsWindGust);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/windspeed", alpacaObservingConditionsWindSpeed);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/refresh", alpacaObservingConditionsRefresh);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/sensordescription", alpacaObservingConditionsSensorDescription);
      apc.on("/api/v1/observingconditions/" ALPACA_DEVICE_NUMBER "/timesincelastupdate", alpacaObservingConditionsTimeSinceLastUpdate);
    #endif

    #if defined(LIGHT_PRESENT) || defined(POWER_PRESENT)
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/action", alpacaDefaultAction);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/commandblind", alpacaMethodNotImplemented);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/commandbool", alpacaMethodNotImplemented);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/commandstring", alpacaMethodNotImplemented);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/connected", alpacaSwitchConnected);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/description", alpacaDescription);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/driverinfo", alpacaDriverInfo);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/driverversion", alpacaDriverVersion);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/interfaceversion", []() { alpacaInterfaceVersion(2); });
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/name", alpacaName);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/supportedactions", alpacaDefaultSupportedActions);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/maxswitch", alpacaSwitchMaxSwitch);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/canwrite", alpacaSwitchCanWrite);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/getswitch", alpacaSwitchGetSwitch);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/getswitchdescription", alpacaSwitchGetSwitchDescription);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/getswitchname", alpacaSwitchGetSwitchName);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/getswitchvalue", alpacaSwitchGetSwitchValue);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/maxswitchvalue", alpacaSwitchMaxSwitchValue);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/minswitchvalue", alpacaSwitchMinSwitchValue);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/setswitch", alpacaSwitchSetSwitch);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/setswitchname", alpacaSwitchSetSwitchName);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/setswitchvalue", alpacaSwitchSetSwitchValue);
      apc.on("/api/v1/switch/" ALPACA_DEVICE_NUMBER "/switchstep", alpacaSwitchSwitchStep);
    #endif

    #if defined(ROOF_PRESENT) || defined(DOME_PRESENT) 
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/action", alpacaDefaultAction);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/commandblind", alpacaMethodNotImplemented);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/commandbool", alpacaMethodNotImplemented);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/commandstring", alpacaMethodNotImplemented);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/connected", alpacaDomeConnected);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/description", alpacaDescription);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/driverinfo", alpacaDriverInfo);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/driverversion", alpacaDriverVersion);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/interfaceversion", []() { alpacaInterfaceVersion(2); });
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/name", alpacaName);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/supportedactions", alpacaDefaultSupportedActions);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/altitude", alpacaDomeAltitude);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/athome", alpacaDomeAtHome);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/atpark", alpacaDomeAtPark);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/azimuth", alpacaDomeAzimuth);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/canfindhome", alpacaDomeCanFindHome);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/canpark", alpacaDomeCanPark);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/cansetaltitude", alpacaDomeCanSetAltitude);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/cansetazimuth", alpacaDomeCanSetAzimuth);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/cansetpark", alpacaDomeCanSetPark);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/cansetshutter", alpacaDomeCanSetShutter);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/canslave", alpacaDomeCanSlave);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/cansyncazimuth", alpacaDomeCanSyncAzimuth);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/shutterstatus", alpacaDomeShutterStatus);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/slaved", alpacaDomeSlaved);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/slewing", alpacaDomeSlewing);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/abortslew", alpacaDomeAbortSlew);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/closeshutter", alpacaDomeCloseShutter);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/findhome", alpacaDomeFindHome);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/openshutter", alpacaDomeOpenShutter);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/park", alpacaDomePark);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/setpark", alpacaDomeSetPark);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/slewtoaltitude", alpacaDomeSlewToAltitude);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/slewtoazimuth", alpacaDomeSlewToAzimuth);
      apc.on("/api/v1/dome/" ALPACA_DEVICE_NUMBER "/synctoazimuth", alpacaDomeSyncToAzimuth);
    #endif

    apc.onNotFound(alpacaNotFoundError);
    apc.begin(ALPACA_PORT);
    alpacaDiscoveryBegin();
  #endif

  #if TIME_LOCATION_SOURCE != OFF
    // get time ready
    #if TIME_LOCATION_SOURCE == DS3231
      tls = new TlsDs3231;
    #elif TIME_LOCATION_SOURCE == DS3234
      tls = new TlsDs3234;
    #elif TIME_LOCATION_SOURCE == GPS
      tls = new TlsGPS;
    #elif TIME_LOCATION_SOURCE == NTP
      tls = new TlsNTP;
    #elif TIME_LOCATION_SOURCE == SD3031
      tls = new TlsSd3031;
    #elif TIME_LOCATION_SOURCE == TEENSY
      tls = new TlsTeensy;
    #endif

    #if TIME_LOCATION_SOURCE == GPS && TIME_LOCATION_PPS_SENSE != OFF
      pps.init();
    #endif
    initError.tls = !tls->init();
    if (initError.tls) { DLF("WRN: Observatory, time source initialization failed"); }
    else { VLF("MSG: Observatory, time source initialized"); }
    #if TIME_LOCATION_SOURCE == GPS
      gpsActive = !initError.tls;
      updateTimeoutTime = millis() + (gpsActive ? GPS_TIMEOUT_MINUTES*60000UL : 24UL*60UL*60UL*1000UL);
      if (tasks.add(5000, 0, true, 7, gpsCheckWrapper, "gpsChk")) {
        VLF("MSG: Observatory, GPS check task started (5s)");
      } else {
        DLF("ERR: Observatory, GPS check task failed");
        tls->stop();
        initError.tls = true;
        gpsActive = false;
      }
    #elif TIME_LOCATION_SOURCE != NTP
      if (!initError.tls) startupTime = now();
    #endif
  #endif

  // start observatory monitor task
  if (tasks.add(200, 0, true, 4, observatoryWrapper, "Obsrvty")) {
    VLF("MSG: Observatory, monitor task started (200ms)");
  } else { DLF("ERR: Observatory, monitor task failed"); }

  if (nv().kv().getInitErrorFlag()) initError.nv = true;

  // finally, start the watchdog
  #if WATCHDOG != OFF
    watchdog.enable(8);
  #endif
}

void Observatory::connectionCheck() {
  #if CONNECT_CHECK_HOURS != OFF
    static int connectionCheckTry = 0;
    static unsigned long nextConnectionCheck = 1000UL*3600UL*(CONNECT_CHECK_HOURS/CHECK_FAST);
    #if OPERATIONAL_MODE >= ETHERNET_FIRST && OPERATIONAL_MODE <= ETHERNET_LAST
      // Startup can complete before DHCP; leave address acquisition to the manager.
      if (!ethernetManager.isReady()) return;
    #endif
    if ((long)(millis() - nextConnectionCheck) > 0) {
      connectionCheckTry++;

      #ifdef CONNECT_CHECK_HOSTNAME
        int success = connectionCheckClient.connect(CONNECT_CHECK_HOSTNAME, CONNECT_CHECK_PORT);
      #else
        int success = connectionCheckClient.connect(connectCheckIP, CONNECT_CHECK_PORT);
      #endif

      if (success) {
        VLF("MSG: Observatory, connection check success");
        connectionCheckClient.stop();
        connectionCheckTry = 0;
        nextConnectionCheck = millis() + (1000UL*3600UL*(CONNECT_CHECK_HOURS/CHECK_FAST));
      } else {
        DLF("WRN: Observatory, connection check FAILED!");
        nextConnectionCheck = millis() + (1000UL*CONNECT_RECHECK_TIME);
      }

    #if WATCHDOG == ON && CONNECT_FAIL_WATCHDOG == ON
      if (!success &&
        #ifdef ROOF_PRESENT
          !roof.isMoving() &&
        #endif
        #ifdef DOME_PRESENT
          !dome.isSlewing() &&
        #endif
        connectionCheckTry >= CONNECT_REBOOT_TRIES) {
        DLF("WRN: Observatory, forcing watchdog reboot!");
        while (true) {};
      }
    #endif

    #if ETHERNET_RESET_PIN != OFF
      if (!success && connectionCheckTry == CONNECT_RESET_TRIES) {

        ethernetManager.restart();

        #ifdef SERIAL_SIP
          SERIAL_SIP.restart();
        #endif

        #ifdef SERIAL_PIP1
          SERIAL_PIP1.restart();
        #endif

        // A hardware reset closes the HTTP listening sockets too.
        #if WEB_SERVER_DEFAULT_INSTANCE == ON
          if (www.webServer != nullptr) www.webServer->begin();
        #endif
        #if ASCOM_ALPACA_SERVER == ON
          if (apc.webServer != nullptr) apc.webServer->begin();
          alpacaDiscoveryBegin();
        #endif

        #if TIME_LOCATION_SOURCE == NTP
          tls->restart();
        #endif

        #if CONNECT_FAIL_WATCHDOG == OFF
          connectionCheckTry = 0;
        #endif
      }
    #endif
    }
  #endif
}

void Observatory::poll() {
  if (nv().kv().getInitErrorFlag()) initError.nv = true;

  connectionCheck();

  #if OPERATIONAL_MODE != OFF && TIME_LOCATION_SOURCE == NTP
    // double check time if it looks like it's not set go back and ask for it again every 10 minutes
    if (now() < 365L*24L*60L*60L) {
      if (!fastNTPSync) { setSyncInterval(10L*60L); fastNTPSync = true; }
    } else {
      if (startupTime == 0) { startupTime = now(); DLF("MSG: Observatory, NTP time synchronized"); }
      if (fastNTPSync) { setSyncInterval(24L*60L*60L); fastNTPSync = false; }
    }
  #endif

  // handle WiFi/Ethernet servers
  #if WEB_SERVER_DEFAULT_INSTANCE == ON
    www.handleClient();
  #endif

  #if ASCOM_ALPACA_SERVER == ON
    apc.handleClient();
    alpacaDiscoveryPoll();
  #endif

  // a wall switch can control lights
  #if LIGHT_SW_SENSE != OFF && LIGHT_WRW_RELAY != OFF
    if (sense.changed(LIGHT_SW_SENSE)) {
      if (sense.isOn(LIGHT_SW_SENSE)) relay.on(LIGHT_WRW_RELAY); else relay.off(LIGHT_WRW_RELAY);
    }
  #endif

  // a wall mounted push button to open/close the roof or shutter
  #ifdef ROOF_PRESENT
    #if ROOF_ACTUATE_SENSE != OFF
      if (!sense.isOn(ROOF_ACTUATE_SENSE)) roofButtonHandled = false; else
      if (!roofButtonHandled && sense.stableMillis(ROOF_ACTUATE_SENSE) > 1000) {
        roofButtonHandled = true;
        #if ROOF_LIMIT_OPENED_SENSE != OFF && ROOF_LIMIT_CLOSED_SENSE != OFF
          if (roof.isMoving()) roof.stop(); else
          if (sense.isOn(ROOF_LIMIT_CLOSED_SENSE)) roof.open(); else roof.close();
        #endif
      }
    #endif
  #endif

}

Observatory observatory;
