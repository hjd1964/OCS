// -----------------------------------------------------------------------------------
// Alpaca process calls
#pragma once

#include <Arduino.h>
#include "../Constants.h"
#include "../../Config.h"
#include "../../Extended.config.h"

#if ASCOM_ALPACA_SERVER == ON

#include "../lib/ethernet/webServer/WebServer.h"
#include "../lib/wifi/webServer/WebServer.h"

#if OPERATIONAL_MODE == WIFI && defined(ESP8266)
  typedef ESP8266WebServer AlpacaWebServer;
#else
  typedef WebServer AlpacaWebServer;
#endif
extern AlpacaWebServer apc;
extern uint32_t alpacaServerTransactionID;

// unique identifiers for this OCS
#define ALPACA_DRIVER_VERSION         "1.0"
#define ALPACA_PORT                   10000
#define ALPACA_DEVICE_NUMBER          "0"

void alpacaDiscoveryBegin();
void alpacaDiscoveryPoll();

// ASCOM exceptions
#define NoException                   0x000
#define InvalidOperationException     0x40B
#define InvalidValueException         0x401
#define NotConnectedException         0x407
#define NotImplementedException       0x400
#define ParkedException               0x408
#define SlavedException               0x409
#define ValueNotSetException          0x402
#define DriverException               0x500

const char InvalidOperationMessage[] = "Invalid Operation";
const char InvalidValueMessage[] = "Invalid Value";
const char NotConnectedMessage[] = "Not connected";
const char NotImplementedMessage[] = "Not implemented";

class AlpacaConnection {
  public:
    bool isConnected() const { return count != 0; }
    void handleConnected();

  private:
    static constexpr uint8_t capacity = 8;
    uint32_t clients[capacity] = {};
    uint8_t count = 0;
};

// setup
extern void alpacaSetup();
extern void alpacaSetupSafetyMonitor();
extern void alpacaSetupObservingConditions();
extern void alpacaSetupSwitch();
extern void alpacaSetupDome();

// management
extern void alpacaManagementApiVersions();
extern void alpacaManagementDescription();
extern void alpacaManagementConfiguredDevices();

// common

// looks up lower case get argument from webserver and returns lower case value string 
extern String alpacaArgLowerCase(String id);
extern bool alpacaJsonStart(int method = HTTP_GET, int alternate = -1);
extern void alpacaJsonFinish(int errorNumber, String errorMessage);
extern void alpacaMethodNotImplemented();
extern void alpacaDescription();
extern void alpacaDriverInfo();
extern void alpacaDriverVersion();
extern void alpacaInterfaceVersion(int version);
extern void alpacaName();

// common defaults
extern void alpacaDefaultAction();
extern void alpacaDefaultSupportedActions();

// error handling
extern void handleRequestFailed();
extern void alpacaServerError();
extern void alpacaNotFoundError();

// ASCOM Safety Monitor methods
extern void alpacaSafetyMonitorConnected();
extern void alpacaSafetyMonitorIsSafe();

// ASCOM Observing Conditions methods
extern void alpacaObservingConditionsConnected();
extern void alpacaObservingConditionsAveragePeriod();
extern void alpacaObservingConditionsCloudCover();
extern void alpacaObservingConditionsDewPoint();
extern void alpacaObservingConditionsHumidity();
extern void alpacaObservingConditionsPressure();
extern void alpacaObservingConditionsRainRate();
extern void alpacaObservingConditionsSkyBrightness();
extern void alpacaObservingConditionsSkyQuality();
extern void alpacaObservingConditionsSkyTemperature();
extern void alpacaObservingConditionsStarFwhm();
extern void alpacaObservingConditionsTemperature();
extern void alpacaObservingConditionsWindDirection();
extern void alpacaObservingConditionsWindGust();
extern void alpacaObservingConditionsWindSpeed();
extern void alpacaObservingConditionsRefresh();
extern void alpacaObservingConditionsSensorDescription();
extern void alpacaObservingConditionsTimeSinceLastUpdate();

// ASCOM Switch methods
extern void alpacaSwitchConnected();
extern void alpacaSwitchMaxSwitch();
extern void alpacaSwitchCanWrite();
extern void alpacaSwitchGetSwitch();
extern void alpacaSwitchGetSwitchDescription();
extern void alpacaSwitchGetSwitchName();
extern void alpacaSwitchGetSwitchValue();
extern void alpacaSwitchMaxSwitchValue();
extern void alpacaSwitchMinSwitchValue();
extern void alpacaSwitchSetSwitch();
extern void alpacaSwitchSetSwitchName();
extern void alpacaSwitchSetSwitchValue();
extern void alpacaSwitchSwitchStep();

// ASCOM Dome methods
extern void alpacaDomeConnected();
extern void alpacaDomeAltitude();
extern void alpacaDomeAtHome();
extern void alpacaDomeAtPark();
extern void alpacaDomeAzimuth();
extern void alpacaDomeCanFindHome();
extern void alpacaDomeCanPark();
extern void alpacaDomeCanSetAltitude();
extern void alpacaDomeCanSetAzimuth();
extern void alpacaDomeCanSetPark();
extern void alpacaDomeCanSetShutter();
extern void alpacaDomeCanSlave();
extern void alpacaDomeCanSyncAzimuth();
extern void alpacaDomeShutterStatus();
extern void alpacaDomeSlaved();
extern void alpacaDomeSlewing();
extern void alpacaDomeAbortSlew();
extern void alpacaDomeCloseShutter();
extern void alpacaDomeFindHome();
extern void alpacaDomeOpenShutter();
extern void alpacaDomePark();
extern void alpacaDomeSetPark();
extern void alpacaDomeSlewToAltitude();
extern void alpacaDomeSlewToAzimuth();
extern void alpacaDomeSyncToAzimuth();

#endif
