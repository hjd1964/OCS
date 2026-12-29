// AutoClose plugin
#include "AutoClose.h"
#include "../../lib/gpioEx/GpioEx.h"
#include <TimeLib.h>

void autoCloseWrapper() { autoClose.poll(); }

bool isTimeValid() { return timeStatus() != timeNotSet; }

void AutoClose::init() {
    #if AUTOCLOSE_OUTPUT_PIN != OFF
    pinModeEx2(AUTOCLOSE_OUTPUT_PIN, OUTPUT, !AUTOCLOSE_OUTPUT_ON); // Ensure off
    #endif
    if (tasks.add(100, 0, true, 3, autoCloseWrapper, "AutoClose")) {
      VLF("MSG: AutoClose, monitor task started (100ms)");
    } else { DLF("ERR: AutoClose, monitor task failed"); }
}
void AutoClose::updateWarningOutput() {
    #if AUTOCLOSE_OUTPUT_PIN != OFF
    if (!overrideEnabled) {
        digitalWrite(AUTOCLOSE_OUTPUT_PIN, !AUTOCLOSE_OUTPUT_ON);
        outputState = false;
        return;
    }
    unsigned long now = millis();
    unsigned long interval = lastIsSafe ? 2000 : 250;
    if (now - lastToggle >= interval) {
        outputState = !outputState;
        digitalWrite(AUTOCLOSE_OUTPUT_PIN, outputState ? AUTOCLOSE_OUTPUT_ON : !AUTOCLOSE_OUTPUT_ON);
        lastToggle = now;
    }
    #endif
}

bool AutoClose::isSafe() const {
    #if STAT_MAINS_SENSE != OFF || WEATHER_RAIN == ON || WEATHER_CLOUD_CVR == ON || WEATHER_WIND_SPD == ON
        return safety.isSafe();
    #else
        return false;
    #endif
}

void AutoClose::poll() {
    lastIsSafe = isSafe();

    // The plugin controls closing only when standard safety closing is disabled.
    #if defined(ROOF_PRESENT) && (ROOF_AUTOCLOSE_SAFETY == OFF)
    if (!overrideEnabled) {    
      if (roofAutoClose && isTimeValid()) {
            if (hour() == 8 && !roofAutoCloseInitiated) {
                roofAutoCloseInitiated = true;
                roof.close();
            }
            if (hour() != 8) roofAutoCloseInitiated = false;
        }
      if (!lastIsSafe) {
        // if the roof isn't closed, and motion is idle, close it
        if (!roof.isClosed() && !roof.isMoving()) roof.close();
      }
    }
    #endif
    updateWarningOutput();
}

bool AutoClose::command(char *reply, char *command, char *parameter, bool *supressFrame, bool *numericReply, CommandError *commandError) {

    if (command[0] == 'S' && command[1] == 'O' && command[2] == 0) {
        // :SO0# or :SO1#
        if (parameter[0] == '0' && parameter[1] == 0) {
            overrideEnabled = false;
            strcpy(reply, "OFF");
            *supressFrame = false;
            *numericReply = false;
            return true;
        } else if (parameter[0] == '1' && parameter[1] == 0) {
            overrideEnabled = true;
            strcpy(reply, "ON");
            *supressFrame = false;
            *numericReply = false;
            return true;
        } else {
            *commandError = CE_PARAM_FORM;
            return false;
        }
    } else if (command[0] == 'G' && command[1] == 'O' && command[2] == 0) {
        // :GO#
        if (parameter[0] == 0) {
            strcpy(reply, overrideEnabled ? "ON" : "OFF");
            *supressFrame = false;
            *numericReply = false;
            return true;
        } else {
            *commandError = CE_PARAM_FORM;
            return false;
        }
    }
    // Not handled
    return false;
}

AutoClose autoClose;
