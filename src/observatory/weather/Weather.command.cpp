// -----------------------------------------------------------------------------------
// Weather/Safety monitor commands

#include "Weather.h"

#ifdef WEATHER_PRESENT

#include "../../lib/environment/Environment.h"
#include "../../lib/environment/adapters/outdoor/SkyQTsl2591.h"
#include "../../lib/convert/Convert.h"
using onstep::environment::Metric;
using onstep::environment::Slot;
using onstep::environment::environment;

bool Weather::command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError) {
  UNUSED(*commandError);
  UNUSED(*numericReply);
  UNUSED(*supressFrame);
  UNUSED(*parameter);
  UNUSED(*command);
  UNUSED(*reply);

  if (command[0] == 'G') {
    //  :G1#  Get outside temperature
    //         Returns: nnn.n#
    if (command[1] == '1' && parameter[0] == 0) {
      sprintF(reply, "%3.1f", environment.getTemperature());
      *numericReply = false;
    } else

    //  :G1N#  Get outside temperature sensor name
    //         Returns: s#
    if (command[1] == '1' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::Temperature));
      *numericReply = false;
    } else

    //  :G2#  Get sky IR temperature
    //         Returns: nnn.n#
    if (command[1] == '2' && parameter[0] == 0) {
      sprintF(reply, "%3.1f", environment.getSkyTemperature());
      *numericReply = false;
    } else

    //  :G2N#  Get sky IR temperature Sensor Name
    //         Returns: s#
    if (command[1] == '2' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::SkyTemperature));
      *numericReply = false;
    } else

    //  :G3#  Get averaged differential sky temperature
    //         Returns: nnn.n#
    //         Cloud classification uses the configured weather thresholds.
    if (command[1] == '3' && parameter[0] == 0) {
      sprintF(reply, "%3.1f", weather.getAvgSkyDiffTemp());
      *numericReply = false;
    } else
  
    //  :Gb#  Get absolute barometric pressure in mbar (not sea-level compensated)
    //         Returns: n.n#
    if (command[1] == 'b' && parameter[0] == 0) {
      sprintF(reply, "%1.1f", environment.getPressure());
      *numericReply = false;
    } else

    //  :GbN#  Get absolute barometric pressure sensor name
    //         Returns: s#
    if (command[1] == 'b' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::Pressure));
      *numericReply = false;
    } else
  
    //  :GC#  Get cloud description
    //         Example: :GC#
    //         Returns: sssss...#
    if (command[1] == 'C' && parameter[0] == 0) {
      strcpy(reply, weather.cloudCoverDescription());
      *numericReply = false;
    } else
  
    //  :Gh#  Get relative humidity reading as Float
    //         Returns: n.n#
    //         where n ranges from 0.0 to 100.0
    if (command[1] == 'h' && parameter[0] == 0) {
      sprintF(reply, "%1.1f", environment.getHumidity());
      *numericReply = false;
    } else

    //  :GhN#  Get relative humidity sensor name
    //         Returns: s#
    if (command[1] == 'h' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::Humidity));
      *numericReply = false;
    } else
  
    //  :GQ#  Get sky quality in mag/arc-sec^2
    //         Returns: nnn.n#
    if ((command[1] == 'Q') && (parameter[0] == 0)) {
      sprintF(reply, "%3.1f", environment.getSkyQuality());
      *numericReply = false;
    } else
  
    #if WEATHER_SENSOR_SKYQ_TSL2591 != OFF
      // :GQC# Get dark state, samples, CH0/CH1 dark offsets, magnitude zero point.
      // State: 0 idle, 1 running, 2 complete, 3 failed. OCS saves calibration in NV.
      if (command[1] == 'Q' && parameter[0] == 'C' && parameter[1] == 0) {
        const auto calibration = tsl2591w.getCalibration();
        // Reserve room in ProcessCmds' 50 bytes for checksum, sequence and '#'.
        // sprintF's portable formatter only supports fixed point.
        snprintf(reply, 45, "%u,%u,%.6g,%.6g,%.6g", (unsigned)tsl2591w.getDarkCalibration(),
          (unsigned)tsl2591w.getDarkCalibrationSamples(), (double)calibration.darkChannel0,
          (double)calibration.darkChannel1, (double)calibration.zeroPoint);
        *numericReply = false;
      } else
    #endif

    //  :GQN#  Get sky quality sensor name
    //         Returns: s#
    if (command[1] == 'Q' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::SkyQuality));
      *numericReply = false;
    } else
  
    //  :GR#  Get rain sensor status
    //         Returns: n#
    //         1# is Rain, 2# is Warn, and 3# is Dry
    if (command[1] == 'R' && parameter[0] == 0) {
      sprintF(reply,"%1.0f", environment.getRain());
      *numericReply = false;
    } else
  
    //  :GRN#  Get rain sensor name
    //         Returns: s#
    if (command[1] == 'R' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::Rain));
      *numericReply = false;
    } else
  
    //  :GS#  Get averaged sky differential temperature
    //         Returns: nnn.n#
    //         Cloud classification uses the configured weather thresholds.
    if ((command[1] == 'S') && (parameter[0] == 0)) {
      sprintF(reply, "%3.1f", weather.getAvgSkyDiffTemp());
      *numericReply = false;
    } else
  
    //  :GW#  Get wind status
    //         Returns: OK#, HIGH#, or platform NaN text followed by # if invalid
    if (command[1] == 'W' && parameter[0] == 0) {
      if (isnan(environment.getWindSpeed())) sprintF(reply, "%1.0f", environment.getWindSpeed()); else
      if (environment.getWindSpeed() > WEATHER_WIND_SPD_THRESHOLD) strcpy(reply, "HIGH"); else strcpy(reply, "OK");
      *numericReply = false;
    } else

    //  :Gw#  Get wind speed
    //         Returns: rounded wind speed in kph or platform NaN text, followed by #
    //
    if (command[1] == 'w' && parameter[0] == 0) {
      sprintF(reply, "%1.0f", environment.getWindSpeed());
      *numericReply = false;
    } else

    //  :GwN#  Get wind sensor name
    //         Returns: s#
    if (command[1] == 'w' && parameter[0] == 'N' && parameter[1] == 0) {
      sprintf(reply, "%s", environment.sourceName(Slot::Outdoor, Metric::WindSpeed));
      *numericReply = false;
    } else return false;
  
  } else

  #if WEATHER_SENSOR_SKYQ_TSL2591 != OFF
    if (command[0] == 'S' && command[1] == 'Q') {
      // :SQD# Capture dark offsets (cover sensor first); :SQ21.5# assigns the
      // latest valid sky acquisition a reference of 21.5 mag/arcsec^2.
      if (parameter[0] == 'D' && parameter[1] == 0) {
        if (!tsl2591w.startDarkCalibration()) *commandError = CE_0;
      } else {
        double reference;
        if (!convert.atof2(parameter, &reference, true)) *commandError = CE_PARAM_FORM;
        else if (!isfinite(reference) || !isfinite((float)reference)) *commandError = CE_PARAM_RANGE;
        else if (!tsl2591w.calibrateSky((float)reference)) *commandError = CE_0;
      }
    } else
  #endif

  if (command[0] == 'I') {
    //  :IW#  get Weather threshold #defines
    //         Returns: 20,-14#, WEATHER_WIND_SPD_THRESHOLD,WEATHER_SAFE_THRESHOLD, N/A if sensor == OFF
    if (command[1] == 'W' && parameter[0] == 0) {
      char ws[20];
      if (WEATHER_WIND_SPD != OFF) { sprintf(ws, "%d", WEATHER_WIND_SPD_THRESHOLD); } else { sprintf(ws, "%s", "N/A"); }
      char wt[20];
      if (WEATHER_CLOUD_CVR != OFF) { sprintf(wt, "%d", WEATHER_SAFE_THRESHOLD); } else { sprintf(wt, "%s", "N/A"); }
      sprintf(reply, "%s,%s", ws, wt);
      *numericReply = false;
    } else return false;
  } else return false;

  return true;
}

#endif
