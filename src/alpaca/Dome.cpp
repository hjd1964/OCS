// -----------------------------------------------------------------------------------
// Alpaca Dome

#include <ArduinoJson.h>

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON && (defined(ROOF_PRESENT) || defined(DOME_PRESENT))

#include "Alpaca.h"
#include "../observatory/roof/Roof.h"
#include "../observatory/dome/Dome.h"

extern JsonDocument alpacaJsonDoc;
AlpacaConnection domeConnection;

#define SHUTTER_STATUS_OPEN 0
#define SHUTTER_STATUS_CLOSED 1
#define SHUTTER_STATUS_OPENING 2
#define SHUTTER_STATUS_CLOSING 3
#define SHUTTER_STATUS_ERROR 4

void alpacaDomeConnected() {
  domeConnection.handleConnected();
}

void alpacaDomeAltitude() {
  if (!alpacaJsonStart()) return;
  #if defined(DOME_PRESENT) && AXIS2_DRIVER_MODEL != OFF
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
    if (!dome.ready) { alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return; }
    alpacaJsonDoc["Value"] = dome.getAltitude();
    alpacaJsonFinish(NoException, "");
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
}

void alpacaDomeAtHome() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
    if (!dome.ready) { alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return; }

    alpacaJsonDoc["Value"] = dome.isHome();

    alpacaJsonFinish(NoException, "");
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
}

void alpacaDomeAtPark() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
    if (!dome.ready) { alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return; }
    alpacaJsonDoc["Value"] = dome.isParked();
    alpacaJsonFinish(NoException, "");
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
}

void alpacaDomeAzimuth() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
    if (!dome.ready) { alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return; }
    alpacaJsonDoc["Value"] = dome.getAzimuth();
    alpacaJsonFinish(NoException, "");
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
}

void alpacaDomeCanFindHome() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanPark() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSetAltitude() {
  if (!alpacaJsonStart()) return;
  #if defined(DOME_PRESENT) && AXIS2_DRIVER_MODEL != OFF
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSetAzimuth() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSetPark() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSetShutter() {
  if (!alpacaJsonStart()) return;
  #ifdef ROOF_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSlave() {
  if (!alpacaJsonStart()) return;
  alpacaJsonDoc["Value"] = false;
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCanSyncAzimuth() {
  if (!alpacaJsonStart()) return;
  #ifdef DOME_PRESENT
    alpacaJsonDoc["Value"] = true;
  #else
    alpacaJsonDoc["Value"] = false;
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeShutterStatus() {
  if (!alpacaJsonStart()) return;
  #ifdef ROOF_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
    int status = SHUTTER_STATUS_ERROR;
    if (roof.isOpening()) status = SHUTTER_STATUS_OPENING; else
    if (roof.isClosing()) status = SHUTTER_STATUS_CLOSING; else
    if (roof.isOpen()) status = SHUTTER_STATUS_OPEN; else
    if (roof.isClosed()) status = SHUTTER_STATUS_CLOSED;
    alpacaJsonDoc["Value"] = status;
    alpacaJsonFinish(NoException, "");
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
}

void alpacaDomeSlaved() {
  if (!alpacaJsonStart(HTTP_GET, HTTP_PUT)) return;
  if (apc.method() == HTTP_GET) {
    alpacaJsonDoc["Value"] = false;
    alpacaJsonFinish(NoException, "");
  } else {
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  }
}

void alpacaDomeSlewing() {
  if (!alpacaJsonStart()) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  bool domeSlewing = false;
  bool roofMoving = false;
  #ifdef DOME_PRESENT
    domeSlewing = dome.isSlewing();
  #endif
  #ifdef ROOF_PRESENT
    roofMoving = roof.isMoving();
  #endif
  alpacaJsonDoc["Value"] = domeSlewing || roofMoving;
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeAbortSlew() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef DOME_PRESENT
    dome.stop();
  #endif
  #ifdef ROOF_PRESENT
    roof.stop();
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeCloseShutter() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef ROOF_PRESENT
    if (roof.isClosing() || (!roof.isMoving() && roof.isClosed())) {
      alpacaJsonFinish(NoException, ""); return;
    }
    if (!roof.close()) {
      alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeFindHome() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef DOME_PRESENT
    if (dome.isParked()) dome.unpark();
    if (dome.findHome() != CE_NONE) {
      alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeOpenShutter() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef ROOF_PRESENT
    if (roof.isOpening() || (!roof.isMoving() && roof.isOpen())) {
      alpacaJsonFinish(NoException, ""); return;
    }
    if (!roof.open()) {
      alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomePark() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef DOME_PRESENT
    if (dome.park() != CE_NONE) {
      alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeSetPark() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return;  }
  #ifdef DOME_PRESENT
    if (dome.setpark() != CE_NONE) {
      alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; 
  #endif
  alpacaJsonFinish(NoException, "");
}

void alpacaDomeSlewToAltitude() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  #if defined(DOME_PRESENT) && AXIS2_DRIVER_MODEL != OFF
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
    String v = alpacaArgLowerCase("altitude");
    if (!v.equals(EmptyStr)) {
      double altitude;
      if (!convert.atof2(v.c_str(), &altitude) || altitude < 0.0 || altitude > 90.0) {
        alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
      }
      if (dome.isParked()) dome.unpark();
      dome.setTargetAltitude(altitude);
      if (dome.gotoAltitudeTarget() != CE_NONE) {
        alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
      }
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return;
  #endif
}

void alpacaDomeSlewToAzimuth() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  #ifdef DOME_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
    String v = alpacaArgLowerCase("azimuth");
    if (!v.equals(EmptyStr)) {
      double azimuth;
      if (!convert.atof2(v.c_str(), &azimuth) || azimuth < 0.0 || azimuth >= 360.0) {
        alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
      }
      if (dome.isParked()) dome.unpark();
      dome.setTargetAzimuth(azimuth);
      if (dome.gotoAzimuthTarget() != CE_NONE) {
        alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
      }
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return;
  #endif
}

void alpacaDomeSyncToAzimuth() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  #ifdef DOME_PRESENT
    if (!domeConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
    String v = alpacaArgLowerCase("azimuth");
    if (!v.equals(EmptyStr)) {
      double azimuth;
      if (!convert.atof2(v.c_str(), &azimuth) || azimuth < 0.0 || azimuth >= 360.0) {
        alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
      }
      if (dome.isParked()) dome.unpark();
      dome.setTargetAzimuth(azimuth);
      CommandError e = dome.syncAzimuthTarget();
      if (e != CE_NONE) {
        alpacaJsonFinish(InvalidOperationException, InvalidOperationMessage); return;
      }
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; 
    }
  #else
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return;
  #endif
}

#endif
