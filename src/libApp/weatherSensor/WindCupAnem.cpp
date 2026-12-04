// -----------------------------------------------------------------------------------------------------------------
// gets windspeed in kph
// this is for a cup anemometer where each rotation causes switch (or hall effect) open/close event(s)
// counts the configured rising or falling edges to calculate wind speed

#include "WindCupAnem.h"
#include "WeatherSensor.h"

#if defined(WEATHER_SENSOR_WIND_CUP) && WEATHER_SENSOR_WIND_CUP != OFF

#include "../../lib/tasks/OnTask.h"

extern float _windspeed;
extern bool _windSpeedAssigned;
extern char _windSpeedName[40];

volatile unsigned long _cupAnemometerPulseCount = 0;

void cupAnemISR() {
  #if defined WEATHER_SENSOR_WIND_CUP_DB && WEATHER_SENSOR_WIND_CUP_DB != OFF
    volatile static unsigned long lastPulseTime = 0;
    long timePassed = (long)(millis() - lastPulseTime);
    if (timePassed <= WEATHER_SENSOR_WIND_CUP_DB) return;
    lastPulseTime = millis();
  #endif
  _cupAnemometerPulseCount++;
}

void cupAnemWrapper() { cupAnem.poll(); }

// setup anemometer
bool CupAnem::init() {
  if (active) return true;

  if (_windSpeedAssigned) return false;

  int index = WEATHER_SENSOR_WIND_CUP - 1;
  if (index < 0 || index > 7 || sensePin[index] < 0) {
    _windspeed = NAN;
    DLF("WRN: CupAnem, configured Sense pin is unavailable");
    return false;
  }
  const int interrupt = digitalPinToInterrupt(sensePin[index]);
  if (interrupt == NOT_AN_INTERRUPT) {
    _windspeed = NAN;
    DLF("WRN: CupAnem, configured Sense pin does not support interrupts");
    return false;
  }

  VF("MSG: CupAnem, start monitor task (default rate priority 1)... ");
  if (tasks.add(WEATHER_SENSOR_SAMPLE_PERIOD, 0, true, 1, cupAnemWrapper, "weaCup")) {
    VLF("success");
    _windSpeedAssigned = true;
    sstrcpy(_windSpeedName, "Generic Cup Anemometer on Digital Input");
    if (WEATHER_SENSOR_WIND_EDGE == FALLING) {
      attachInterrupt(interrupt, cupAnemISR, FALLING);
    } else if (WEATHER_SENSOR_WIND_EDGE == RISING) {
      attachInterrupt(interrupt, cupAnemISR, RISING);
    }
    active = true;
  } else { VLF("FAILED!"); }

  return active;
}

// update
void CupAnem::poll() {
  if (!active) return;

  static unsigned long checkTime = 0;
  long timeElapsed = (long)(millis() - checkTime);
  checkTime = millis();

  cli();
  long pulseCountThisElapsed = _cupAnemometerPulseCount;
  _cupAnemometerPulseCount = 0;
  sei();

  // convert pulses per sample period to PPM
  float PPM = pulseCountThisElapsed*(60000.0F/(float)timeElapsed);
  _windspeed = WEATHER_SENSOR_WIND_CUP2KPH(PPM);
  weatherSensor.updated(WM_WIND_SPEED);
}

CupAnem cupAnem;

#endif
