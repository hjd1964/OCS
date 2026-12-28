// -----------------------------------------------------------------------------------------------------------------
// Observatory thermostat

#include "Thermostat.h"

#ifdef THERMOSTAT_PRESENT

#include "../../lib/tasks/OnTask.h"
#include "../../lib/nv/Nv.h"

#include "../../lib/environment/Environment.h"
using onstep::environment::environment;

#include "../../libApp/relay/Relay.h"

#include "../roof/Roof.h"

void thermostatWrapper() { thermostat.poll(); }

// this gets called once on startup to initialize any thermostat sensors
void Thermostat::init() {
  if (!nv().kv().getOrInit("HEAT_SETPOINT", heatSetpoint)) { DLF("WRN: Nv, init failed for HEAT_SETPOINT"); }
  if (!nv().kv().getOrInit("COOL_SETPOINT", coolSetpoint)) { DLF("WRN: Nv, init failed for COOL_SETPOINT"); }
  if (!nv().kv().getOrInit("HUMIDITY_SETPOINT", humiditySetpoint)) { DLF("WRN: Nv, init failed for HUMIDITY_SETPOINT"); }

  // start polling task
  VF("MSG: Thermostat, start monitor task (rate 5 min priority 7)... ");
  if (tasks.add(5*60*1000UL, 0, true, 7, thermostatWrapper, "Thermst")) { VLF("success"); } else { VLF("FAILED!"); }
}

// control temperature & humidity in observatory, call once every 5 minutes
void Thermostat::poll() {
  t2 = t1;
  t1 = environment.getThermostatTemperature();
  if (isnan(t2)) t2 = t1;
  averageTemperature = (t1 + t2)/2.0; // average last two readings
  humidity = environment.getThermostatHumidity();

  #if HEAT_RELAY != OFF
    if (!isnan(averageTemperature) && averageTemperature < getHeatSetpoint() && getHeatSetpoint() != 0
     #if HEAT_WITH_ROOF_OPEN != ON && ROOF != OFF
        && roof.isClosed()
      #endif
      ) {
      relay.on(HEAT_RELAY);
    } else {
      relay.off(HEAT_RELAY);
    }
  #endif

  #if COOL_RELAY != OFF
    if (!isnan(averageTemperature) && averageTemperature > getCoolSetpoint() && getCoolSetpoint() != 0
      #if COOL_WITH_ROOF_OPEN != ON && ROOF != OFF
        && roof.isClosed()
      #endif
      #if WEATHER_TEMPERATURE == ON
        && (isnan(environment.getTemperature()) || environment.getTemperature() <= averageTemperature)
      #endif
    ) {
      relay.on(COOL_RELAY);
    } else {
      relay.off(COOL_RELAY);
    }
  #endif

  #if HUMIDITY_RELAY != OFF
    float setpoint = getHumiditySetpoint();
    if (!isfinite(humidity) || !isfinite(setpoint) || setpoint == 0
      #if HUMIDITY_WITH_ROOF_OPEN != ON && ROOF != OFF
        || !roof.isClosed()
      #endif
      ) {
      relay.off(HUMIDITY_RELAY);
    } else if (humidity > setpoint) {
      relay.on(HUMIDITY_RELAY);
    } else if (humidity < setpoint - 5) {
      relay.off(HUMIDITY_RELAY);
    }
  #endif
}

void Thermostat::setHeatSetpoint(float value) {
  heatSetpoint = value;
  #if HEAT_RELAY != OFF
    if (heatSetpoint == 0.0F) relay.off(HEAT_RELAY);
  #endif
  nv().kv().put("HEAT_SETPOINT", heatSetpoint);
}

float Thermostat::getHeatSetpoint() {
  return heatSetpoint;
}

void Thermostat::setCoolSetpoint(float value) {
  coolSetpoint = value;
  #if COOL_RELAY != OFF
    if (coolSetpoint == 0.0F) relay.off(COOL_RELAY);
  #endif
  nv().kv().put("COOL_SETPOINT", coolSetpoint);
}

float Thermostat::getCoolSetpoint() {
  return coolSetpoint;
}

float Thermostat::getTemperature() {
  return environment.getThermostatTemperature();
}

float Thermostat::getHumidity() {
  return environment.getThermostatHumidity();
}

void Thermostat::setHumiditySetpoint(float value) {
  humiditySetpoint = value;
  #if HUMIDITY_RELAY != OFF
    if (humiditySetpoint == 0.0F) relay.off(HUMIDITY_RELAY);
  #endif
  nv().kv().put("HUMIDITY_SETPOINT", humiditySetpoint);
}

float Thermostat::getHumiditySetpoint() {
  return humiditySetpoint;
}

Thermostat thermostat;

#endif
