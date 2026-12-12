// Observatory safety monitoring

#include "Safety.h"

#include <TimeLib.h>  // from here: https://github.com/PaulStoffregen/Time

#include "../../lib/tasks/OnTask.h"
#include "../../lib/sense/Sense.h"

#include "../../lib/environment/Environment.h"
using onstep::environment::environment;

#include "../weather/Weather.h"
#include "../roof/Roof.h"

void safetyWrapper() { safety.poll(); }

bool validTime() { return timeStatus() != timeNotSet; }

void Safety::init() {
  // start polling task
  VF("MSG: Safety, start monitor task (rate 1s priority 3)... ");
  if (tasks.add(1000, 0, true, 3, safetyWrapper, "Safety")) { VLF("success"); } else { VLF("FAILED!"); }
}

bool Safety::isSafe() const {
  return safe;
}

void Safety::update() {
  bool safe = true;

  #if STAT_MAINS_SENSE != OFF
    // check for mains power out
    if (sense.isOn(STAT_MAINS_SENSE)) {
      delayForMains = 0;
    } else {
      if (delayForMains < STAT_MAINS_SAFETY_DELAY) delayForMains++; else safe = false;
    }
  #endif

  #ifdef WEATHER_PRESENT
    float f;
    UNUSED(f);

    #if WEATHER_RAIN == ON
      // check for invalid or wet (1=Wet, 2=Warn, 3=Dry)
      f = environment.getRain();
      if (isnan(f) || f < 2.0F) safe = false;
    #endif
    
    #if WEATHER_CLOUD_CVR == ON
      // check for invalid or above WEATHER_SAFE_THRESHOLD
      f = weather.getAvgSkyDiffTemp();
      if (isnan(f) || f < -200 || f > WEATHER_SAFE_THRESHOLD) safe = false;
    #endif
    
    #if WEATHER_WIND_SPD == ON
      // check for invalid or wind speed too high
      f = environment.getWindSpeed();
      if (isnan(f) || f < 0 || f > WEATHER_WIND_SPD_THRESHOLD) safe = false;

      #if WEATHER_WIND_ACCUMULATE > 0
        if (!isnan(f) && f > WEATHER_WIND_SPD_THRESHOLD && wa < waMax) wa += (f * WEATHER_WIND_ACCUMULATE);        
        if (wa > waMax) wa = waMax;
        if (!isnan(f) && f <= WEATHER_WIND_SPD_THRESHOLD && wa > 0) wa -= ((WEATHER_WIND_SPD_THRESHOLD - f) / WEATHER_WIND_ACCUMULATE);
        if (wa < 0) wa = 0;
        if (wa > 0) safe = false;
      #endif
    #endif
  #endif

  this->safe = safe;
}

void Safety::poll() {
  update();

  #ifdef ROOF_PRESENT
    // auto close the roof at 8am if requested
    if (roofAutoClose && validTime()) {
      if (hour() == 8 && !roofAutoCloseInitiated) {
        // if motion is idle
        if (!roof.isMoving()) {
          // and the roof isn't closed, close it
          if (!roof.isClosed()) roof.close();
          roofAutoCloseInitiated = true;
        }
      }
      if (hour() == 9) roofAutoCloseInitiated = false;
    }

    #if ROOF_AUTOCLOSE_SAFETY == ON
      // close the roof if safety status calls for it
      if (!isSafe()) {
        // if the roof isn't closed, and motion is idle, close it
        if (!roof.isClosed() && !roof.isMoving()) roof.close();
      }
    #endif
  #endif
}

Safety safety;
