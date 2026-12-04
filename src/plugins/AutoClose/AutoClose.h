// AutoClose plugin

/* This plugin replaces the existing roof auto-close functionality with a version
*  that allows the user to disable auto-closing of the roof by sending a command.
*  The intended use is for when the observatory is manned and being debugged where
*  the user does not want the roof to close automatically on bad weather conditions,
*  but still wants to monitor the weather conditions and have the ability to enable
*  auto-closing when desired.
*  A definable output pin is also provided to allow for a warning light that the auto
*  close is disabled and current safety status.
*/


#pragma once

#include "../../lib/commands/CommandErrors.h"
#include "../../Common.h"
#include "../../lib/tasks/OnTask.h"
#include "../../observatory/safety/Safety.h"
#include "../../observatory/roof/Roof.h"

// User configuration for warning output
#define AUTOCLOSE_OUTPUT_PIN    OFF // Set to pin number or OFF to disable
#define AUTOCLOSE_OUTPUT_ON    HIGH // Set to HIGH or LOW for ON state

class AutoClose {
public:
    void init();
    void loop();
    bool isSafe() const;
    float gustCount() { return safety.gustCount(); }
    void poll();
    bool roofAutoClose = false;
    // Command interface
    bool command(char *reply, char *command, char *parameter, bool *supressFrame, bool *numericReply, CommandError *commandError);
private:
    bool roofAutoCloseInitiated = false;
    bool overrideEnabled = false;
    bool lastIsSafe = true;
    unsigned long lastToggle = 0;
    bool outputState = false;
    void updateWarningOutput();
};

extern AutoClose autoClose;
