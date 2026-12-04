// Dome Goto control
#pragma once

#include "../../../Common.h"

#ifdef DOME_PRESENT

#include "../../../lib/commands/CommandErrors.h"

class Goto {
  public:
    void init();
    bool command(char reply[], char command[], char parameter[], bool *suppressFrame, bool *numericReply, CommandError *commandError);

    // move all enabled axes, or an individual axis, to their targets
    CommandError request();
    CommandError requestAzimuth();
    CommandError requestAltitude();
    // establish the azimuth reference at the target while stopped
    CommandError requestSync();

    float getTargetAzimuth();
    void setTargetAzimuth(float azm);
    #if AXIS2_DRIVER_MODEL != OFF
      float getTargetAltitude();
      void setTargetAltitude(float alt);
    #endif
    // Home uses the configured coordinates without selecting an equivalent angle.
    void setHomeTargets();

  private:
    bool isAzimuthTargetValid();
    bool isAltitudeTargetValid();

    float targetAzm = AXIS1_HOME_DEFAULT;
    float targetAlt = AXIS2_HOME_DEFAULT;
};

extern Goto goTo;

#endif
