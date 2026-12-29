// -----------------------------------------------------------------------------------
// Observatory commands

#include "../Common.h"
#include "../lib/tasks/OnTask.h"
#include <TimeLib.h>

#include "../lib/convert/Convert.h"
#include "../lib/sense/Sense.h"
#include "../lib/tls/Tls.h"

#include "../libApp/analog/Analog.h"

#include "Observatory.h"
#include "safety/Safety.h"
#include "power/Power.h"
#include "lighting/Lighting.h"
#include "thermostat/Thermostat.h"
#include "weather/Weather.h"
#include "roof/Roof.h"
#include "dome/Dome.h"
#include "../plugins/Plugins.config.h"

extern time_t startupTime;

bool Observatory::command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError) {

  #if PLUGIN1 != OFF && PLUGIN1_COMMAND_PROCESSING == ON
    if (PLUGIN1.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN2 != OFF && PLUGIN2_COMMAND_PROCESSING == ON
    if (PLUGIN2.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN3 != OFF && PLUGIN3_COMMAND_PROCESSING == ON
    if (PLUGIN3.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN4 != OFF && PLUGIN4_COMMAND_PROCESSING == ON
    if (PLUGIN4.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN5 != OFF && PLUGIN5_COMMAND_PROCESSING == ON
    if (PLUGIN5.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN6 != OFF && PLUGIN6_COMMAND_PROCESSING == ON
    if (PLUGIN6.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN7 != OFF && PLUGIN7_COMMAND_PROCESSING == ON
    if (PLUGIN7.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif
  #if PLUGIN8 != OFF && PLUGIN8_COMMAND_PROCESSING == ON
    if (PLUGIN8.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  if (power.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;

  #ifdef LIGHT_PRESENT
    if (lighting.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  #ifdef THERMOSTAT_PRESENT
    if (thermostat.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  #ifdef WEATHER_PRESENT
    if (weather.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  #ifdef ROOF_PRESENT
    if (roof.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  #ifdef DOME_PRESENT
    if (dome.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  #endif

  if (command[0] == 'G') {
    #if OPERATIONAL_MODE == WIFI
      // :GXNW#  WiFi link status, manager state, and station IP address.
      if (command[1] == 'X' && strcmp(parameter, "NW") == 0) {
        IPAddress ip = WiFi.localIP();
        snprintf(reply, 48, "%d,%d,%u.%u.%u.%u", (int)WiFi.status(), wifiManager.active ? 1 : 0,
                 (unsigned int)ip[0], (unsigned int)ip[1], (unsigned int)ip[2], (unsigned int)ip[3]);
        *numericReply = false;
      } else
    #endif
    //  :GAn#  Get analog channel n; use 1..9 or A..F for channels 1..15
    //         Example: :GA1#
    //         Returns: normalized reading times 1023, rounded, or NaN text, followed by #
    //         Full scale is HAL_VCC; channel 16 has no command encoding here.
    if (command[1] == 'A' && parameter[1] == 0) {
      if ((parameter[0] >= '1' && parameter[0] <= '9') || (parameter[0] >= 'A' && parameter[0] <= 'F')) {
        int i = parameter[0] - '0';
        if (i > 9) i -= 7;
        *numericReply = false;
        sprintF(reply, "%0.0f", roundf(analogInputs.read(i)*1023.0F));
      } else *commandError = CE_PARAM_RANGE;
    } else

    //  :GP#  Get power status
    //         Returns: OK#, OUT#, or N/A#
    //         
    if (command[1] == 'P' && parameter[0] == 0) {
      #if STAT_MAINS_SENSE != OFF
        if (sense.isOn(STAT_MAINS_SENSE)) strcpy(reply, "OK"); else strcpy(reply, "OUT"); 
      #else
        strcpy(reply, "N/A");
      #endif
      *numericReply = false;
    } else

    //  :GSn#  Get Digital Sense n state
    //         Example: :GS1#
    //         Returns: ON#, OFF#
    if (command[1] == 'S' && parameter[1] == 0) {
      if (parameter[0] >= '1' && parameter[0] <= '6') {
        int i = parameter[0] - '0';
        if (sense.isOn(i)) strcpy(reply, "ON"); else strcpy(reply, "OFF");
      *numericReply = false;
      } else *commandError = CE_PARAM_RANGE;
    } else

    //  :Gs#  Get safety status
    //         Example: :Gs#
    //         Returns: SAFE#, UNSAFE#
    if (command[1] == 's' && parameter[0] == 0) {
      if (safety.isSafe()) strcpy(reply,"SAFE"); else strcpy(reply,"UNSAFE");
      *numericReply = false;
    } else return false;
  } else

  if (command[0] == 'I') {
    //  :IN#  get version Number
    //         Returns: s#
    if (command[1] == 'N' && parameter[0] == 0) {
      sprintf(reply, "%d.%02d%s", (int)firmware.version.major, (int)firmware.version.minor, firmware.version.patch);
      *numericReply = false;
    } else

    //  :IP#  get Product (compatibility)
    //         Returns: s#
    if (command[1] == 'P' && parameter[0] == 0) {
      strcpy(reply, firmware.name);
      *numericReply = false;
    } else

    //  :IT#  Get roof interlock delays in seconds
    //         Returns: 1.5,2.0#, ROOF_INTERLOCK_PRE_MOVE_TIME,ROOF_INTERLOCK_POST_MOVE_TIME
    if (command[1] == 'T' && parameter[0] == 0) {
      char pre[16], post[16];
      sprintF(pre, "%.1f", ROOF_INTERLOCK_PRE_MOVE_TIME);
      sprintF(post, "%.1f", ROOF_INTERLOCK_POST_MOVE_TIME);
      sprintf(reply, "%s,%s", pre, post);
      *numericReply = false;
    } else return false;
  } else

  if (command[0] == 'S') {
    //  :SU[MM/DD/YYYY,HH:MM:SS]#
    //            Set the UTC Date and Time
    //            Return: 0 failure, 1 success; years 2022..3000 (SD3031: through 2099).
    if (command[1] == 'U') {
      if (strlen(parameter) == 19 && parameter[2] == '/' && parameter[5] == '/' && parameter[10] == ',' && parameter[13] == ':' && parameter[16] == ':') {
        for (int i = 0; i < 19; i++) {
          if (i == 2 || i == 5 || i == 10 || i == 13 || i == 16) continue;
          if (parameter[i] < '0' || parameter[i] > '9') {
            *commandError = CE_PARAM_FORM;
            return true;
          }
        }
        char dateText[11];
        memcpy(dateText, parameter, 10);
        dateText[10] = 0;
        GregorianDate date;
        double hours;
        if (convert.dateToGregorian(&date, dateText) && date.year >= 2022 && date.year <= 3000 &&
            convert.hmsToDouble(&hours, &parameter[11], PM_HIGH)) {
          long seconds = lround(hours*3600.0);
          #if TIME_LOCATION_SOURCE == SD3031
            if (date.year > 2099) { *commandError = CE_PARAM_RANGE; return true; }
          #endif
          tls->set(date.year, date.month, date.day, seconds/3600, (seconds/60)%60, seconds%60);
          #if TIME_LOCATION_SOURCE == DS3231 || TIME_LOCATION_SOURCE == DS3234 || TIME_LOCATION_SOURCE == SD3031 || TIME_LOCATION_SOURCE == TEENSY
            initError.tls = !tls->isReady();
            if (!initError.tls && startupTime == 0) startupTime = now();
            if (initError.tls) *commandError = CE_0;
          #endif
        } else *commandError = CE_PARAM_RANGE;
      } else *commandError = CE_PARAM_FORM;
    } else

    //  :SW#  Set the watchdog reset flag
    #if WATCHDOG != OFF
      if (command[1] == 'W' && parameter[0] == 0) {
        #ifdef ROOF_PRESENT
          if (roof.isMoving()) { *commandError = CE_SLEW_IN_MOTION; return true; }
        #endif
        #ifdef DOME_PRESENT
          if (dome.isSlewing()) { *commandError = CE_SLEW_IN_MOTION; return true; }
        #endif
        strcpy(reply, "Rebooting in a few seconds...");
        *numericReply = false;
        tasks.add(1000, 0, false, 7, lockup, "lockup");
      } else
    #endif
      return false;
  } else return false;

  return true;
};
