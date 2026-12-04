// Observatory safety monitoring

#pragma once

#include "../../Common.h"

class Safety {
  public:
    void init();

    // return the result of the most recent one-second safety check
    bool isSafe() const;
    float gustCount() {return wa;}

    void poll();

    bool roofAutoClose = ROOF_AUTOCLOSE_DAWN_DEFAULT == ON;

  private:
    void update();

    // Treat configured safety inputs as unsafe until the first check.
    bool safe = STAT_MAINS_SENSE == OFF && WEATHER_RAIN != ON &&
                WEATHER_CLOUD_CVR != ON && WEATHER_WIND_SPD != ON;
    bool roofAutoCloseInitiated = false;
    int delayForMains = 0; // counter for delay period
    float wa = 0; // Wind speed accumulator
    float waMax = 600; // Maximum of 10minutes wind speed safety accumulator
};

extern Safety safety;
