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
  if (tasks.add(1000, 0, true, 3, safetyWrapper, "Safety")) {
    VLF("MSG: Safety, monitor task started (1s)");
  } else { DLF("ERR: Safety, monitor task failed"); }
}

bool Safety::isSafe() const {
  return safe;
}

void Safety::update() {
  bool safe = true;
  uint8_t reasons = 0;

  #if STAT_MAINS_SENSE != OFF
    // check for mains power out
    if (sense.isOn(STAT_MAINS_SENSE)) {
      delayForMains = 0;
    } else {
      if (delayForMains < STAT_MAINS_SAFETY_DELAY) delayForMains++; else { safe = false; reasons |= 1; }
    }
  #endif

  #ifdef WEATHER_PRESENT
    float f;
    UNUSED(f);

    #if WEATHER_RAIN == ON
      // check for invalid or wet (1=Wet, 2=Warn, 3=Dry)
      f = environment.getRain();
      if (isnan(f) || f < 2.0F) { safe = false; reasons |= 2; }
    #endif
    
    #if WEATHER_CLOUD_CVR == ON
      // check for invalid or above WEATHER_SAFE_THRESHOLD
      f = weather.getAvgSkyDiffTemp();
      if (isnan(f) || f < -200 || f > WEATHER_SAFE_THRESHOLD) { safe = false; reasons |= 4; }
    #endif
    
    #if WEATHER_WIND_SPD == ON
      // check for invalid or wind speed too high
      f = environment.getWindSpeed();
      if (isnan(f) || f < 0 || f > WEATHER_WIND_SPD_THRESHOLD) { safe = false; reasons |= 8; }

      #if WEATHER_WIND_ACCUMULATE > 0
        if (!isnan(f) && f > WEATHER_WIND_SPD_THRESHOLD && wa < waMax) wa += (f * WEATHER_WIND_ACCUMULATE);        
        if (wa > waMax) wa = waMax;
        if (!isnan(f) && f <= WEATHER_WIND_SPD_THRESHOLD && wa > 0) wa -= ((WEATHER_WIND_SPD_THRESHOLD - f) / WEATHER_WIND_ACCUMULATE);
        if (wa < 0) wa = 0;
        if (wa > 0) { safe = false; reasons |= 8; }
      #endif
    #endif
  #endif

  this->safe = safe;
  #if DEBUG != OFF && DEBUG != PROFILER
    static uint8_t previousReasons = 0;
    static bool reported = false;
    if (!reported || reasons != previousReasons) {
      if (reasons) {
        DF("WRN: Safety, unsafe:");
        if (reasons & 1) D(" mains");
        if (reasons & 2) D(" rain");
        if (reasons & 4) D(" cloud");
        if (reasons & 8) D(" wind");
        DL("");
      } else if (reported) { DLF("MSG: Safety, conditions safe"); }
      else { VLF("MSG: Safety, conditions safe"); }
      previousReasons = reasons;
      reported = true;
    }
  #else
    UNUSED(reasons);
  #endif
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
