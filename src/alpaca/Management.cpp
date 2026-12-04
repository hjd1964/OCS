// -----------------------------------------------------------------------------------
// Alpaca management

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON

#include <ArduinoJson.h>
#include "Alpaca.h"
#include "../observatory/safety/Safety.h"

extern JsonDocument alpacaJsonDoc;

void alpacaManagementApiVersions() {
  if (!alpacaJsonStart()) return;
  JsonArray versions = alpacaJsonDoc["Value"].to<JsonArray>();
  versions.add(1);
  alpacaJsonFinish(NoException, "");
}

void alpacaManagementDescription() {
  if (!alpacaJsonStart()) return;
  JsonObject values = alpacaJsonDoc["Value"].to<JsonObject>();
  values["ServerName"] = "OCS Observatory Control System";
  values["Manufacturer"] = "OnCue";
  values["ManufacturerVersion"] = ocsVersion;
  values["Location"] = "Philadelphia PA, USA";
  alpacaJsonFinish(NoException, "");
}

void alpacaManagementConfiguredDevices() {
  if (!alpacaJsonStart()) return;
  JsonArray devices = alpacaJsonDoc["Value"].to<JsonArray>();
  JsonDocument device;
  #if defined(WEATHER_PRESENT) || STAT_MAINS_SENSE != OFF
    device.clear();
    device["DeviceName"] = "OCS Safety Monitor";
    device["DeviceType"] = "SafetyMonitor";
    device["DeviceNumber"] = 0;
    device["UniqueID"] = ALPACA_ID_SAFETY;
    devices.add(device);
  #endif

  #if defined(WEATHER_PRESENT)
    device.clear();
    device["DeviceName"] = "OCS Observing Conditions";
    device["DeviceType"] = "ObservingConditions";
    device["DeviceNumber"] = 0;
    device["UniqueID"] = ALPACA_ID_WEATHER;
    devices.add(device);
  #endif

  #if defined(LIGHT_PRESENT) || defined(POWER_PRESENT)
    device.clear();
    device["DeviceName"] = "OCS Switch";
    device["DeviceType"] = "Switch";
    device["DeviceNumber"] = 0;
    device["UniqueID"] = ALPACA_ID_SWITCH;
    devices.add(device);
  #endif

  #if defined(ROOF_PRESENT) || defined(DOME_PRESENT) 
    device.clear();
    device["DeviceName"] = "OCS Dome";
    device["DeviceType"] = "Dome";
    device["DeviceNumber"] = 0;
    device["UniqueID"] = ALPACA_ID_DOME;
    devices.add(device);
  #endif

  alpacaJsonFinish(NoException, "");
}

#endif
