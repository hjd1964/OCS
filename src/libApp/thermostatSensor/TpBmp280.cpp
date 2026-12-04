// -----------------------------------------------------------------------------------------------------------------------------
// BMP280 (I2C) for inside Temperature and Pressure
#include "TpBmp280.h"
#include "ThermostatSensor.h"

#if defined(THERMOSTAT_SENSOR_TP_BMP280) && THERMOSTAT_SENSOR_TP_BMP280 != OFF

#include "../../lib/tasks/OnTask.h"

#include <Adafruit_BMP280.h>          // https://github.com/adafruit/Adafruit_BMP280_Library
                                      // and https://github.com/adafruit/Adafruit_Sensor
Adafruit_BMP280 bmp280SensorT(&HAL_WIRE);

extern float _inside_temperature;
extern bool _inside_temperatureAssigned;

extern float _inside_pressure;
extern bool _inside_pressureAssigned;

void thermostatBmp280Wrapper() { bmp280t.poll(); }

bool Bmp280t::init() {
  if (active) return true;

  if (_inside_temperatureAssigned || _inside_pressureAssigned) return false;

  if (bmp280SensorT.begin(THERMOSTAT_SENSOR_TP_BMP280)) {
    bmp280SensorT.setSampling(Adafruit_BMP280::MODE_FORCED, Adafruit_BMP280::SAMPLING_X1,
                              Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::FILTER_OFF);
    // follow any I2C device in-library init with a reset of the I2C bus speed
    #ifdef HAL_WIRE_RESET_AFTER_CONNECT
      HAL_WIRE.end();
      HAL_WIRE.begin();
    #endif
    HAL_WIRE_SET_CLOCK();

    VF("MSG: Bmp280t, start monitor task (rate 30s priority 7)... ");
    if (tasks.add(30000, 0, true, 7, thermostatBmp280Wrapper, "thsBmp")) {
      VLF("success");
      _inside_temperatureAssigned = true;
      _inside_pressureAssigned = true;
      active = true;
    } else { VLF("FAILED!"); }
  } else { DF("WRN: Bmp280t.init(), BMP280 (I2C 0x"); if (DEBUG != OFF) SERIAL_DEBUG.print(THERMOSTAT_SENSOR_TP_BMP280, HEX); DLF(") not found"); }

  return active;
}

// update
void Bmp280t::poll() {
  if (!active) return;
  _inside_temperature = bmp280SensorT.readTemperature();
  thermostatSensor.updated(TM_TEMPERATURE);
  tasks.yield(1000);
  _inside_pressure = bmp280SensorT.readPressure()/100.0;
  thermostatSensor.updated(TM_PRESSURE);
  bmp280SensorT.takeForcedMeasurement();
}

Bmp280t bmp280t;

#endif
