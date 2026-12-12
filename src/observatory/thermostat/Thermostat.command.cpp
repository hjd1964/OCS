// -----------------------------------------------------------------------------------------------------------------
// Observatory thermostat commands

#include "Thermostat.h"

#ifdef THERMOSTAT_PRESENT

#include "../../lib/convert/Convert.h"
#include "../../lib/environment/Environment.h"
using onstep::environment::environment;

bool Thermostat::command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError) {
  UNUSED(*commandError);
  UNUSED(*numericReply);
  UNUSED(*supressFrame);
  UNUSED(*parameter);
  UNUSED(*command);
  UNUSED(*reply);

  if (command[0] == 'G') {
    #if HEAT_RELAY != OFF
      //  :GH#  Get Heat setpoint
      //         Example: :GH#
      //         Returns: 0# or 21.5#, 0 or temperature in C
      if (command[1] == 'H' && parameter[0] == 0) {
        sprintF(reply, "%.6f", getHeatSetpoint());
        convert.stripNumericStr(reply);
        *numericReply = false;
      } else
    #endif
    #if COOL_RELAY != OFF
      //  :GV#  Get Cool/Vent setpoint
      //         Example: :GV#
      //         Returns: 0# or 30.5#, 0 or temperature in C
      if (command[1] == 'V' && parameter[0] == 0) {
        sprintF(reply, "%.6f", getCoolSetpoint());
        convert.stripNumericStr(reply);
        *numericReply = false;
      } else
    #endif
    #if HUMIDITY_RELAY != OFF
      //  :GD#  Get Humidity setpoint
      //         Example: :GD#
      //         Returns: 0# or 55#, 0 or humidity in %
      if (command[1] == 'D' && parameter[0] == 0) {
        int i = getHumiditySetpoint();
        sprintf(reply, "%d", i);
        *numericReply = false;
      } else
    #endif
    //  :GT#  Get Thermostat status
    //         Example: :GT#
    //         Returns: 22.3,58.7#, temperature in deg. C, humidity in %
    if (command[1] == 'T' && parameter[0] == 0) {
      float t = getTemperature();
      float h = getHumidity();
      char strT[20], strH[20];
      sprintF(strT, "%.1f", t);
      sprintF(strH, "%.1f", h);
      sprintf(reply, "%s,%s", strT, strH);
      *numericReply = false;
    } else
      return false;
  } else

  if (command[0] == 'S') {
    #if HEAT_RELAY != OFF
      //  :SHn#  Set heat n = decimal temperature in deg. C, 0-40
      //         Example: :SH0# turns heat off
      //         Example: :SH21.5# heat setpoint 21.5 deg. C
      //         Returns: 1 on success
      if (command[1] == 'H') {
        double value;
        if (!convert.atof2(parameter, &value, false)) *commandError = CE_PARAM_FORM; else
        if (value >= 0.0 && value <= 40.0) {
          setHeatSetpoint(value);
        } else *commandError = CE_PARAM_RANGE;
      } else
    #endif
    #if COOL_RELAY != OFF
      //  :SCn#  Set cool n = decimal temperature in deg. C, 0-40
      //         Example: :SC0# turns cooling off
      //         Example: :SC30.5# cool setpoint 30.5 deg. C
      //         Returns: 1 on success
      if (command[1] == 'C') {
        double value;
        if (!convert.atof2(parameter, &value, false)) *commandError = CE_PARAM_FORM; else
        if (value >= 0.0 && value <= 40.0) {
          setCoolSetpoint(value);
        } else *commandError = CE_PARAM_RANGE;
      } else
    #endif
    #if HUMIDITY_RELAY != OFF
      //  :SDnnn#  Set humidity nnn = humidity in %
      //         Example: :SD0# turns dehumidifying off
      //         Example: :SD55# dehumidifying setpoint 55%
      //         Returns: 1 on success
      if (command[1] == 'D') {
        int16_t i;
        if (!convert.atoi2(parameter, &i, false)) *commandError = CE_PARAM_FORM; else
        if (i == 0) {
          setHumiditySetpoint(0);
        } else
        if (i >= 1 && i <= 80) {
          setHumiditySetpoint(i);
        } else *commandError = CE_PARAM_RANGE;
      } else
    #endif
      return false;
  } else

  if (command[0] == 'I') {
    //  :It#  get Thermostat relay #defines
    //         Returns: 8,9,-1#, HEAT_RELAY, COOL_RELAY, HUMIDITY_RELAY, -1 for undefined relay
    if (command[1] == 't' && parameter[0] == 0) {
      sprintf(reply, "%i,%i,%i", HEAT_RELAY, COOL_RELAY, HUMIDITY_RELAY);
      *numericReply = false;
    } else 
      return false;
  } else
    return false;

  return true;
}

#endif
