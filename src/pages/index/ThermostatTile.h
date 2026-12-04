// thermostat -----------------------------------------------------------------
#pragma once

#include "../../Common.h"

#if THERMOSTAT == ON
  #include "../Pages.common.h"

  void thermostatTile();
  void thermostatTileAjax();
  void thermostatTileGet();

  const char htmlThermostatBegin[] PROGMEM =
  "<div class='obsControl'>"
  "<b>" L_THERMOSTAT "</b> (0 = OFF)<br />";

  const char htmlThermostatEnd[] PROGMEM = "</div>\r\n";

  const char htmlThermostatTemperatureBeg[] PROGMEM =
  "&nbsp;&nbsp;" L_TEMPERATURE_INSIDE "<div id='tstat_T' class='aStatus'>";
  const char htmlThermostatTemperatureEnd[] PROGMEM =
  "</div><br />";

  #if THERMOSTAT_HUMIDITY == ON
    const char htmlThermostatHumidityBeg[] PROGMEM =
    "&nbsp;&nbsp;" L_HUMIDITY_INSIDE "<div id='tstat_H' class='aStatus'>";
    const char htmlThermostatHumidityEnd[] PROGMEM =
    "</div><br />";
  #endif

  const char htmlThermostatHeatBeg[] PROGMEM =
  "<div><label for='tstat_heat'>&nbsp;&nbsp;&nbsp;" L_HEAT "</label>"
  "<span style='float:right; margin-right:20px;'>";

  const char htmlThermostatCoolBeg[] PROGMEM =
  "<div><label for='tstat_cool'>&nbsp;&nbsp;&nbsp;" L_COOL_VENT "</label>"
  "<span style='float:right; margin-right:20px;'>";

  const char htmlThermostatHumidityControlBeg[] PROGMEM =
  "<div><label for='tstat_humidity'>&nbsp;&nbsp;&nbsp;" L_HUMIDITY_INSIDE "</label>"
  "<span style='float:right; margin-right:20px;'>";

  const char htmlThermostatInput[] PROGMEM =
  "<input type='number' id='%s' min='0' max='%d' step='any' autocomplete='off' "
  "style='width:60px; border-radius:5px; color-scheme:" COLOR_THEME "; color:" COLOR_THEMED_INPUT_TEXT "; background-color:" COLOR_CONTROL_SELECTED "' "
  "onchange='s(this.id,value)' value='%d'>";

  const char htmlThermostatTempEnd[] PROGMEM =
  #if DISPLAY_UNITS == IMPERIAL
    " &deg;F</span></div><br />";
  #else
    " &deg;C</span></div><br />";
  #endif

  const char htmlThermostatHumidityControlEnd[] PROGMEM = " %</span></div><br />";
#endif
