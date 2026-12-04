// Weather sensors
#pragma once

#include "../../Common.h"

// set default altitude to 100 meters if not specified
#ifndef WEATHER_ALTITUDE
  #define WEATHER_ALTITUDE 100
#endif

enum WeatherMeasure {
  WM_TEMPERATURE, WM_SKY_TEMPERATURE, WM_WIND_SPEED,
  WM_PRESSURE, WM_HUMIDITY, WM_SKY_QUALITY, WM_RAIN, WM_COUNT
};

class WeatherSensor {
  public:
    void init();

    // Call after a sensor read; only valid readings refresh the sample time.
    void updated(WeatherMeasure measure);
    // Seconds since a valid sample, or -1 if none has been received.
    float age(WeatherMeasure measure);
    float age(); // most recent sample of any measurement

    // Registered sensor availability, independent of current readings.
    bool hasTemperature() const;
    bool hasSkyTemperature() const;
    bool hasWindspeed() const;
    bool hasPressure() const;
    bool hasHumidity() const;
    bool hasSkyQuality() const;

    // gets outside temperature in deg. C
    float temperature();
    char* temperatureName();

    // gets sky IR temperature in deg. C
    float skyTemperature();
    char* skyTemperatureName();

    // gets windspeed in kph
    float windspeed();
    char* windspeedName();

    // gets barometric pressure in mb (absolute)
    float pressure();
    char* pressureName();

    // gets barometric pressure in mb (sea level relative)
    float pressureSeaLevel();

    // gets relative humidity in %
    float humidity();
    char* humidityName();

    // gets rain sensor info. 1 is Rain, 2 is Warn, and 3 is Dry
    float rain();
    char* rainSenseName();

    // gets sky brightness in mag/arc-sec^2
    float skyQuality();
    char* skyQualityName();

  private:
    float value(WeatherMeasure measure, bool timed = true);
    uint32_t updateTime[WM_COUNT] = {};
    uint8_t updateMask = 0;
};

extern WeatherSensor weatherSensor;
