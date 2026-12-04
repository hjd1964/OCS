// Thermostat sensors

#include "ThermostatSensor.h"

#include "TphBme280.h"
#include "TpBmp280.h"
#include "TpBmp085.h"
#include "ThDht.h"
#include "ThSi7021.h"
#include "TAnalog.h"

float _inside_temperature = NAN;
bool _inside_temperatureAssigned = false;

float _inside_pressure = NAN;
bool _inside_pressureAssigned = false;

float _inside_humidity = NAN;
bool _inside_humidityAssigned = false;

void ThermostatSensor::init(){
  // slow down i2c so long distances work, still plenty fast for our little data being moved around
  HAL_WIRE_SET_CLOCK();

  #if defined(THERMOSTAT_SENSOR_TPH_BME280) && THERMOSTAT_SENSOR_TPH_BME280 != OFF
    bme280t.init();
  #endif

  #if defined(THERMOSTAT_SENSOR_TP_BMP280) && THERMOSTAT_SENSOR_TP_BMP280 != OFF
    bmp280t.init();
  #endif

  #if defined(THERMOSTAT_SENSOR_TP_BMP085) && THERMOSTAT_SENSOR_TP_BMP085 != OFF
    bmp085t.init();
  #endif

  #if defined(THERMOSTAT_SENSOR_TH_SI7021) && THERMOSTAT_SENSOR_TH_SI7021 != OFF
    si7021t.init();
  #endif

  #if defined(THERMOSTAT_SENSOR_TH_DHT) && THERMOSTAT_SENSOR_TH_DHT != OFF
    dhtt.init();
  #endif

  #if defined(THERMOSTAT_SENSOR_T_ANALOG) && THERMOSTAT_SENSOR_T_ANALOG != OFF
    analogTemperaturet.init();
  #endif
}

void ThermostatSensor::updated(ThermostatMeasure measure) {
  if (isfinite(value(measure, false))) {
    updateTime[measure] = millis();
    updateMask |= 1U << measure;
  }
}

float ThermostatSensor::age(ThermostatMeasure measure) {
  if (measure < 0 || measure >= TM_COUNT || !(updateMask & (1U << measure))) return -1.0F;
  return (uint32_t)(millis() - updateTime[measure])/1000.0F;
}

// Validate raw samples separately from their age so a new sample can recover
// an expired reading. Expiry also clears the cached value until the next read.
float ThermostatSensor::value(ThermostatMeasure measure, bool timed) {
  if (measure < 0 || measure >= TM_COUNT) return NAN;
  bool stale = timed && (!(updateMask & (1U << measure)) ||
                        (uint32_t)(millis() - updateTime[measure]) >= THERMOSTAT_SENSOR_TIMEOUT*1000UL);
  switch (measure) {
    case TM_TEMPERATURE:
      if (stale || _inside_temperature < -60.0F || _inside_temperature > 60.0F) _inside_temperature = NAN;
      return _inside_temperature;
    case TM_PRESSURE:
      if (stale || _inside_pressure < 100.0F || _inside_pressure > 1100.0F) _inside_pressure = NAN;
      return _inside_pressure;
    case TM_HUMIDITY:
      if (_inside_humidity > 100.0F) _inside_humidity = 100.0F;
      if (stale || _inside_humidity < 0.0F) _inside_humidity = NAN;
      return _inside_humidity;
    default: return NAN;
  }
}

// gets inside temperature in deg. C; NAN if unavailable, expired, or invalid
float ThermostatSensor::temperature() {
  return value(TM_TEMPERATURE);
}

// gets inside barometric pressure in mb (absolute); NAN if unavailable, expired, or invalid
float ThermostatSensor::pressure() {
  return value(TM_PRESSURE);
}

// gets inside barometric pressure in mb (sea level relative)
float ThermostatSensor::pressureSeaLevel() {
  return (pressure()/powf(1.0-((float)(WEATHER_ALTITUDE))/44330.0F, 5.255F));
}

// gets inside relative humidity in %; NAN if unavailable, expired, or invalid
float ThermostatSensor::humidity() {
  return value(TM_HUMIDITY);
}

ThermostatSensor thermostatSensor;
