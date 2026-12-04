// -----------------------------------------------------------------------------------
// Alpaca Safety Monitor

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON && (defined(WEATHER_PRESENT) || STAT_MAINS_SENSE != OFF)

#include <ArduinoJson.h>
#include "Alpaca.h"
#include "../observatory/safety/Safety.h"

extern JsonDocument alpacaJsonDoc;
AlpacaConnection safetyMonitorConnection;

void alpacaSafetyMonitorConnected() {
  safetyMonitorConnection.handleConnected();
}

void alpacaSafetyMonitorIsSafe() {
  if (!alpacaJsonStart()) return;
  if (safetyMonitorConnection.isConnected()) alpacaJsonDoc["Value"] = safety.isSafe(); else alpacaJsonDoc["Value"] = false;
  alpacaJsonFinish(NoException, "");
}

#endif
