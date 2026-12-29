// Dome parking control
#pragma once

#include "../../../Common.h"

#ifdef DOME_PRESENT

#include "../../../lib/commands/CommandErrors.h"

enum ParkState: uint8_t {PS_UNPARKED, PS_PARKING, PS_PARKED, PS_PARK_FAILED, PS_UNPARKING};

#pragma pack(1)
typedef struct ParkPosition {
  float azimuth;               // in degrees
  float altitude;              // in degrees, or NAN if axis 2 is inactive
} ParkPosition;

#define ParkSettingsSize 9
typedef struct ParkSettings {
  ParkPosition position;
  ParkState state;
} ParkSettings;
#pragma pack()

static_assert(sizeof(ParkSettings) == ParkSettingsSize, "Unexpected park settings size");

class Park {
  public:
    // load settings and restore parked coordinates after the axes initialize
    void init();

    bool command(char *reply, char *command, char *parameter, bool *suppressFrame, bool *numericReply, CommandError *commandError);

    // save the current position as park
    CommandError set();
    // move to the saved park position
    CommandError request();
    // return a parked dome to operation
    CommandError restore();

    void requestAborted();
    void requestDone(bool success);
    // clear park state without erasing the saved park position
    void reset();
    // restore normal backlash after interrupted parking and deceleration
    void restoreBacklash();

    ParkState state = PS_UNPARKED;
    ParkSettings settings = {{0.0F, 0.0F}, PS_UNPARKED};
    bool backlashRestorePending = false;

  private:
    void save();
    bool unparkRequiresRestart();
    bool parkedThisSession = false;
    bool unparkRestartRequired = false;
};

extern Park park;

#endif
