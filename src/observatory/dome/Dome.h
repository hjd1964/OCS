// Dome control
#pragma once

#include "../../Common.h"

#ifdef DOME_PRESENT

#include "../../locales/Locale.h" 
#include "../../lib/axis/Axis.h"
#include "park/Park.h"
#include "home/Home.h"
#include "goto/Goto.h"

#pragma pack(1)
typedef struct BacklashCoordinate {
  float azimuth;               // in degrees
  float altitude;              // in degrees
} BacklashCoordinate;

#define DomeSettingsSize 8
typedef struct DomeSettings {
  BacklashCoordinate backlash;
} DomeSettings;
#pragma pack()

static_assert(sizeof(DomeSettings) == DomeSettingsSize, "Unexpected dome settings size");

extern Motor& motor1;
extern Axis axis1;

#if AXIS2_DRIVER_MODEL != OFF
  extern Motor& motor2;
  extern Axis axis2;
#endif

class Dome {
  public:
    void init();

    // process commands associated with the DOME
    bool command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError);

    // reset dome at the home position
    CommandError reset();

    // get dome target azimuth (0 to 360 degrees)
    inline float getTargetAzimuth() { return goTo.getTargetAzimuth(); }

    #if AXIS2_DRIVER_MODEL != OFF
      // get dome target altitude (0 to 90 degrees)
      inline float getTargetAltitude() { return goTo.getTargetAltitude(); }

      // set dome goto target altitude (0 to 90 degrees)
      inline void setTargetAltitude(float alt) { goTo.setTargetAltitude(alt); }
    #endif

    // set dome goto target azimuth (0 to 360 degrees)
    inline void setTargetAzimuth(float azm) { goTo.setTargetAzimuth(azm); }

    // get dome azimuth (0 to 360 degrees, or NAN if not ready)
    inline float getAzimuth() {
      if (!ready) return NAN;
      float z = axis1.getInstrumentCoordinate();
      if (z < 0.0F) z += 360.0F;
      return z;
    }

    // dome altitude (0 to 90 degrees, or NAN if inactive or not ready)
    inline float getAltitude() {
      if (!ready) return NAN;
      #if AXIS2_DRIVER_MODEL != OFF
        return axis2.getInstrumentCoordinate();
      #else
       return NAN;
      #endif
    }

    // dome goto targets on all enabled axes
    CommandError gotoTarget();
    // dome goto azimuth
    CommandError gotoAzimuthTarget();
    // dome sync azimuth
    CommandError syncAzimuthTarget();
    // dome goto altitude
    CommandError gotoAltitudeTarget();

    // move to the home position
    CommandError findHome();

    // stop slew
    void stop();

    // dome park
    CommandError park();
    // dome unpark
    CommandError unpark();
    // dome set park
    CommandError setpark();

    // check if dome is slewing
    bool isSlewing();
    // check if dome is parked
    bool isParked();
    // check if stopped at the configured home position
    bool isHome();

    // return dome status message
    const char* statusMessage();

    // poll dome to monitor motion
    void monitor();

    DomeSettings settings = {{0.0F, 0.0F}};

    bool ready = false;

  private:
    char statusMsg[40] = L_STOPPED;
};

extern Dome dome;

#endif
