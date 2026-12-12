// thermostat -----------------------------------------------------------------
#include "ThermostatTile.h"

#if THERMOSTAT == ON
  #include "../../lib/environment/Environment.h"
using onstep::environment::environment;

  #include "../../libApp/relay/Relay.h"
  #include "../../observatory/thermostat/Thermostat.h"

  void getThermostatTemperatureStr(char *temp);
  #if THERMOSTAT_HUMIDITY == ON
    void getThermostatHumidityStr(char *temp);
  #endif

  // setpoints in display units (0 = OFF)
  #if HEAT_RELAY != OFF
    int heatSetpointDisplay() {
      #if DISPLAY_UNITS == IMPERIAL
        if (thermostat.getHeatSetpoint() == 0) return 0;
        return round(thermostat.getHeatSetpoint()*(9.0/5.0) + 32.0);
      #else
        return round(thermostat.getHeatSetpoint());
      #endif
    }
  #endif

  #if COOL_RELAY != OFF
    int coolSetpointDisplay() {
      #if DISPLAY_UNITS == IMPERIAL
        if (thermostat.getCoolSetpoint() == 0) return 0;
        return round(thermostat.getCoolSetpoint()*(9.0/5.0) + 32.0);
      #else
        return round(thermostat.getCoolSetpoint());
      #endif
    }
  #endif

  void thermostatTile() {
    char temp[300];

    strcpy_P(temp, htmlThermostatBegin);
    www.sendContent(temp);

    strcpy_P(temp, htmlThermostatTemperatureBeg);
    www.sendContent(temp);

    getThermostatTemperatureStr(temp);
    www.sendContent(temp);

    strcpy_P(temp, htmlThermostatTemperatureEnd);
    www.sendContent(temp);

    #if THERMOSTAT_HUMIDITY == ON
      strcpy_P(temp, htmlThermostatHumidityBeg);
      www.sendContent(temp);

      getThermostatHumidityStr(temp);
      www.sendContent(temp);

      strcpy_P(temp, htmlThermostatHumidityEnd);
      www.sendContent(temp);
    #endif

    www.sendContent(F("<br />"));

    #if DISPLAY_UNITS == IMPERIAL
      const int maxTemp = 104;
    #else
      const int maxTemp = 40;
    #endif
    UNUSED(maxTemp);

    #if HEAT_RELAY != OFF
      strcpy_P(temp, htmlThermostatHeatBeg);
      www.sendContent(temp);
      sprintf_P(temp, htmlThermostatInput, "tstat_heat", maxTemp, heatSetpointDisplay());
      www.sendContent(temp);
      strcpy_P(temp, htmlThermostatTempEnd);
      www.sendContent(temp);
    #endif

    #if COOL_RELAY != OFF
      strcpy_P(temp, htmlThermostatCoolBeg);
      www.sendContent(temp);
      sprintf_P(temp, htmlThermostatInput, "tstat_cool", maxTemp, coolSetpointDisplay());
      www.sendContent(temp);
      strcpy_P(temp, htmlThermostatTempEnd);
      www.sendContent(temp);
    #endif

    #if HUMIDITY_RELAY != OFF
      strcpy_P(temp, htmlThermostatHumidityControlBeg);
      www.sendContent(temp);
      sprintf_P(temp, htmlThermostatInput, "tstat_humidity", 80, (int)round(thermostat.getHumiditySetpoint()));
      www.sendContent(temp);
      strcpy_P(temp, htmlThermostatHumidityControlEnd);
      www.sendContent(temp);
    #endif

    strcpy_P(temp, htmlThermostatEnd);
    www.sendContent(temp);
  }

  void thermostatTileAjax() {
    char temp[80];
    getThermostatTemperatureStr(temp);
    www.sendContent("tstat_T|"); www.sendContent(temp); www.sendContent("\n");

    #if THERMOSTAT_HUMIDITY == ON
      getThermostatHumidityStr(temp);
      www.sendContent("tstat_H|"); www.sendContent(temp); www.sendContent("\n");
    #endif

    // setpoint inputs, so changes made by other clients show up here
    #if HEAT_RELAY != OFF
      sprintf(temp, "tstat_heat&%d\n", heatSetpointDisplay());
      www.sendContent(temp);
    #endif
    #if COOL_RELAY != OFF
      sprintf(temp, "tstat_cool&%d\n", coolSetpointDisplay());
      www.sendContent(temp);
    #endif
    #if HUMIDITY_RELAY != OFF
      sprintf(temp, "tstat_humidity&%d\n", (int)round(thermostat.getHumiditySetpoint()));
      www.sendContent(temp);
    #endif
  }

  void thermostatTileGet() {
    #if HEAT_RELAY != OFF
      String heat = www.arg("tstat_heat");
      if (!heat.equals(EmptyStr)) {
        double f;
        if (convert.atof2(heat.c_str(), &f)) {
          #if DISPLAY_UNITS == IMPERIAL
            if (f != 0.0) f = (f - 32.0)*(5.0/9.0);
          #endif
          if (f >= 0.0 && f <= 40.0) thermostat.setHeatSetpoint(f);
        }
      }
    #endif

    #if COOL_RELAY != OFF
      String cool = www.arg("tstat_cool");
      if (!cool.equals(EmptyStr)) {
        double f;
        if (convert.atof2(cool.c_str(), &f)) {
          #if DISPLAY_UNITS == IMPERIAL
            if (f != 0.0) f = (f - 32.0)*(5.0/9.0);
          #endif
          if (f >= 0.0 && f <= 40.0) thermostat.setCoolSetpoint(f);
        }
      }
    #endif

    #if HUMIDITY_RELAY != OFF
      String humidity = www.arg("tstat_humidity");
      if (!humidity.equals(EmptyStr)) {
        double f;
        if (convert.atof2(humidity.c_str(), &f) && f >= 0.0 && f <= 80.0) thermostat.setHumiditySetpoint(f);
      }
    #endif
  }

  void getThermostatTemperatureStr(char *temp) {
    float t = environment.getThermostatTemperature();
    if (isnan(t)) {
      strcpy_P(temp, htmlStringInvalid);
    } else {
      #if DISPLAY_UNITS == IMPERIAL
        t = t*(9.0/5.0) + 32.0;
        sprintF(temp, "%6.1f &deg;F ", t);
      #else
        sprintF(temp, "%6.1f &deg;C ", t);
      #endif

      #if HEAT_RELAY != OFF
        if (relay.isOn(HEAT_RELAY)) strcat(temp, "^"); else
      #endif
      #if COOL_RELAY != OFF
        if (relay.isOn(COOL_RELAY)) strcat(temp, "*"); else 
      #endif
      strcat(temp, "-");
    }
  }

  #if THERMOSTAT_HUMIDITY == ON
    void getThermostatHumidityStr(char *temp) {
      float h = environment.getThermostatHumidity();
      if (isnan(h)) {
        strcpy_P(temp, htmlStringInvalid);
      } else {
        sprintF(temp, "%5.1f %% ", h);
      }
      #if HUMIDITY_RELAY != OFF
        if (relay.isOn(HUMIDITY_RELAY)) strcat(temp, "ˇ"); else strcat(temp, "-");
      #endif
    }
  #endif

#endif
