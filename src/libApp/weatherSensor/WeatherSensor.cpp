// Weather sensors

#include "WeatherSensor.h"

#include "TphBme280.h"
#include "TpBmp280.h"
#include "TpBmp085.h"
#include "ThDht.h"
#include "ThSi7021.h"
#include "TAnalog.h"
#include "CloudMlx90614.h"
#include "RainGeneric.h"
#include "RainDigital.h"
#include "SkyQTsl2591.h"
#include "WindCupAnem.h"
#include "WindModernRevP.h"

// in degrees Celsius
float _temperature = NAN;
bool _temperatureAssigned = false;
char _temperatureName[40] = "None";

// in degrees Celsius
float _skyTemperature = NAN;
bool _skyTemperatureAssigned = false;
char _skyTemperatureName[40] = "None";

// in kph
float _windspeed = NAN;
bool _windSpeedAssigned = false;
char _windSpeedName[40] = "None";

// in mb
float _pressure = NAN;
bool _pressureAssigned = false;
char _pressureName[40] = "None";

// relative humidity in %
float _humidity = NAN;
bool _humidityAssigned = false;
char _humidityName[40] = "None";

// 1, 2, 3
float _rainSense = NAN;
bool _rainSenseAssigned = false;
char _rainSenseName[40] = "None";

// in mag/arc-sec^2
float _skyQuality = NAN;
bool _skyQualityAssigned = false;
char _skyQualityName[40] = "None";

void WeatherSensor::init() {
  // slow down i2c so long distances work, still plenty fast for our little data being moved around
  HAL_WIRE_SET_CLOCK();

  #if defined(WEATHER_SENSOR_TPH_BME280) && WEATHER_SENSOR_TPH_BME280 != OFF
    bme280w.init();
  #endif

  #if defined(WEATHER_SENSOR_TP_BMP280) && WEATHER_SENSOR_TP_BMP280 != OFF
    bmp280w.init();
  #endif

  #if defined(WEATHER_SENSOR_TP_BMP085) && WEATHER_SENSOR_TP_BMP085 != OFF
    bmp085w.init();
  #endif

  #if defined(WEATHER_SENSOR_TH_SI7021) && WEATHER_SENSOR_TH_SI7021 != OFF
    si7021w.init();
  #endif

  #if defined(WEATHER_SENSOR_T_ANALOG) && WEATHER_SENSOR_T_ANALOG != OFF
    analogTemperaturew.init();
  #endif

  #if defined(WEATHER_SENSOR_TH_DHT) && WEATHER_SENSOR_TH_DHT != OFF
    dhtw.init();
  #endif

  #if defined(WEATHER_SENSOR_WIND_CUP) && WEATHER_SENSOR_WIND_CUP != OFF
    cupAnem.init();
  #endif

  #if defined(WEATHER_SENSOR_WIND_REV_P) && WEATHER_SENSOR_WIND_REV_P != OFF
    windRevP.init();
  #endif

  #if defined(WEATHER_SENSOR_RAIN_GENERIC) && WEATHER_SENSOR_RAIN_GENERIC != OFF
    rainGeneric.init();
  #endif

  #if defined(WEATHER_SENSOR_RAIN_DIGITAL) && WEATHER_SENSOR_RAIN_DIGITAL != OFF
    rainDigital.init();
  #endif

  #if defined(WEATHER_SENSOR_CLOUD_MLX90614) && WEATHER_SENSOR_CLOUD_MLX90614 != OFF
    mlx90614w.init();
  #endif

  #if defined(WEATHER_SENSOR_SKYQ_TSL2591) && WEATHER_SENSOR_SKYQ_TSL2591 != OFF
    tsl2591w.init();
  #endif
}

void WeatherSensor::updated(WeatherMeasure measure) {
  if (isfinite(value(measure, false))) {
    updateTime[measure] = millis();
    updateMask |= 1U << measure;
  }
}

float WeatherSensor::age(WeatherMeasure measure) {
  if (measure < 0 || measure >= WM_COUNT || !(updateMask & (1U << measure))) return -1.0F;
  return (uint32_t)(millis() - updateTime[measure])/1000.0F;
}

float WeatherSensor::age() {
  float newest = -1.0F;
  for (int i = 0; i < WM_COUNT; i++) {
    float elapsed = age((WeatherMeasure)i);
    if (elapsed >= 0.0F && (newest < 0.0F || elapsed < newest)) newest = elapsed;
  }
  return newest;
}

// Validate raw samples separately from their age so a new sample can recover
// an expired reading. Expiry also clears the cached value until the next read.
float WeatherSensor::value(WeatherMeasure measure, bool timed) {
  if (measure < 0 || measure >= WM_COUNT) return NAN;
  bool stale = timed && (!(updateMask & (1U << measure)) ||
                        (uint32_t)(millis() - updateTime[measure]) >= WEATHER_SENSOR_TIMEOUT*1000UL);
  switch (measure) {
    case WM_TEMPERATURE:
      if (stale || _temperature < -60.0F || _temperature > 60.0F) _temperature = NAN;
      return _temperature;
    case WM_SKY_TEMPERATURE:
      if (stale || _skyTemperature < -100.0F || _skyTemperature > 100.0F) _skyTemperature = NAN;
      return _skyTemperature;
    case WM_WIND_SPEED:
      if (stale || _windspeed < 0.0F || _windspeed > 250.0F) _windspeed = NAN;
      return _windspeed;
    case WM_PRESSURE:
      if (stale || _pressure < 100.0F || _pressure > 1100.0F) _pressure = NAN;
      return _pressure;
    case WM_HUMIDITY:
      if (_humidity > 100.0F) _humidity = 100.0F;
      if (stale || _humidity < 0.0F) _humidity = NAN;
      return _humidity;
    case WM_RAIN:
      if (stale || (_rainSense != 1.0F && _rainSense != 2.0F && _rainSense != 3.0F)) _rainSense = NAN;
      return _rainSense;
    case WM_SKY_QUALITY:
      if (stale) _skyQuality = NAN;
      return _skyQuality;
    default: return NAN;
  }
}

// -----------------------------------------------------------------------------------------------------------------
// gets outside temperature in deg. C
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::temperature() {
  return value(WM_TEMPERATURE);
}
char* WeatherSensor::temperatureName() { return _temperatureName; }
bool WeatherSensor::hasTemperature() const { return _temperatureAssigned; }

// -----------------------------------------------------------------------------------------------------------------
// gets sky IR temperature in deg. C
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::skyTemperature() {
  return value(WM_SKY_TEMPERATURE);
}
char* WeatherSensor::skyTemperatureName() { return _skyTemperatureName; }
bool WeatherSensor::hasSkyTemperature() const { return _skyTemperatureAssigned; }

// -----------------------------------------------------------------------------------------------------------------
// gets windspeed in kph
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::windspeed() {
  return value(WM_WIND_SPEED);
}
char* WeatherSensor::windspeedName() { return _windSpeedName; }
bool WeatherSensor::hasWindspeed() const { return _windSpeedAssigned; }

// -----------------------------------------------------------------------------------------------------------------
// gets barometric pressure in mb
// returns NAN if unavailable, expired, or invalid; absolute pressure
float WeatherSensor::pressure() {
  return value(WM_PRESSURE);
}
char* WeatherSensor::pressureName() { return _pressureName; }
bool WeatherSensor::hasPressure() const { return _pressureAssigned; }

float WeatherSensor::pressureSeaLevel() {
  return (pressure()/powf(1.0-((float)(WEATHER_ALTITUDE))/44330.0F, 5.255F));
}

// -----------------------------------------------------------------------------------------------------------------
// gets relative humidity in %
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::humidity() {
  return value(WM_HUMIDITY);
}
char* WeatherSensor::humidityName() { return _humidityName; }
bool WeatherSensor::hasHumidity() const { return _humidityAssigned; }

// -----------------------------------------------------------------------------------------------------------------
// gets rain sensor info. 1 is Rain, 2 is Warn, and 3 is Dry
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::rain() {
  return value(WM_RAIN);
}
char* WeatherSensor::rainSenseName() { return _rainSenseName; }

// -----------------------------------------------------------------------------------------------------------------
// gets sky brightness in mag/arc-sec^2
// returns NAN if unavailable, expired, or invalid
float WeatherSensor::skyQuality() {
  return value(WM_SKY_QUALITY);
}
char* WeatherSensor::skyQualityName() { return _skyQualityName; }
bool WeatherSensor::hasSkyQuality() const { return _skyQualityAssigned; }

WeatherSensor weatherSensor;
