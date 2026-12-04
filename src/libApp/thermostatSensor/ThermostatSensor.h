// Thermostat sensors
#pragma once

#include "../../Common.h"

// set default altitude to 100 meters if not specified
#ifndef WEATHER_ALTITUDE
  #define WEATHER_ALTITUDE 100
#endif

enum ThermostatMeasure { TM_TEMPERATURE, TM_PRESSURE, TM_HUMIDITY, TM_COUNT };

class ThermostatSensor {
  public:
    void init();

    // Call after a sensor read; only valid readings refresh the sample time.
    void updated(ThermostatMeasure measure);
    // Seconds since a valid sample, or -1 if none has been received.
    float age(ThermostatMeasure measure);

    // gets inside temperature in deg. C
    float temperature();

    // gets inside barometric pressure in mb (absolute)
    float pressure();

    // gets inside barometric pressure in mb (sea level relative)
    float pressureSeaLevel();

    // gets inside relative humidity in %
    float humidity();

  private:
    float value(ThermostatMeasure measure, bool timed = true);
    uint32_t updateTime[TM_COUNT] = {};
    uint8_t updateMask = 0;
};

extern ThermostatSensor thermostatSensor;
