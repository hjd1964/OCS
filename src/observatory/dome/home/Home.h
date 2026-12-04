// Dome homing control
#pragma once

#include "../../../Common.h"

#ifdef DOME_PRESENT

#include "../../../lib/commands/CommandErrors.h"

enum HomeState: uint8_t {HS_NONE, HS_HOMING};

class Home {
  public:
    void init();

    bool command(char *reply, char *command, char *parameter, bool *suppressFrame, bool *numericReply, CommandError *commandError);

    // find the configured home switches, or goto home using the current reference
    CommandError request();
    // assign the configured home coordinates at the current physical position
    CommandError reset();
    // check the home position with axis wrapping and step rounding
    bool isHome();

    void requestAborted();
    void requestDone(bool success);

    HomeState state = HS_NONE;
    bool failed = false;
};

extern Home home;

#endif
