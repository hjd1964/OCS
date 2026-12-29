// Dome target, Goto, and Sync commands
#include "Goto.h"

#ifdef DOME_PRESENT

#include "../Dome.h"

bool Goto::command(char reply[], char command[], char parameter[], bool *suppressFrame, bool *numericReply, CommandError *commandError) {
  if (command[0] != 'D') return false;

  // :Dz[D.D]#  Dome Set Azimuth target (0 to 360 degrees)
  //         Returns: nothing
  if (command[1] == 'z') {
    if (!dome.ready) { *commandError = CE_SLEW_ERR_HARDWARE_FAULT; *numericReply = false; return true; }
    double azimuth;
    if (!convert.atof2(parameter, &azimuth)) *commandError = CE_PARAM_FORM; else
    if (azimuth < 0.0 || azimuth > 360.0) *commandError = CE_PARAM_RANGE; else
    setTargetAzimuth(azimuth);
    *numericReply = false;
  } else

#if AXIS2_DRIVER_MODEL != OFF
  // :Da[D.D]#  Dome Set Altitude target (0 to 90 degrees)
  //         Returns: nothing
  if (command[1] == 'a') {
    if (!dome.ready) { *commandError = CE_SLEW_ERR_HARDWARE_FAULT; *numericReply = false; return true; }
    double altitude;
    if (!convert.atof2(parameter, &altitude)) *commandError = CE_PARAM_FORM; else
    if (altitude < 0.0 || altitude > 90.0) *commandError = CE_PARAM_RANGE; else
    setTargetAltitude(altitude);
    *numericReply = false;
  } else
#endif

  // :DN#       Dome Sync Target (Azimuth only)
  //            Returns:
  //              See :DS# command; one character without a trailing #.
  if (command[1] == 'N' && parameter[0] == 0) {
    CommandError e = requestSync();
    strcpy(reply,"0");
    if (e >= CE_SLEW_ERR_BELOW_HORIZON && e <= CE_SLEW_ERR_UNSPECIFIED) reply[0] = (char)(e - CE_SLEW_ERR_BELOW_HORIZON) + '1';
    if (e == CE_NONE) reply[0] = '0';
    *numericReply = false;
    *suppressFrame = true;
    *commandError = e;
  } else

  // :DS#       Dome Goto Target
  //            Returns:
  //              0=Goto is possible
  //              1=below the horizon limit
  //              2=above overhead limit
  //              3=controller in standby
  //              4=dome is parked
  //              5=Goto in progress
  //              6=outside configured axis limits
  //              7=hardware fault
  //              8=already in motion
  //              9=unspecified error
  //            Reply is one character without #. Only the slew-error range
  //            is encoded; other errors currently fall back to 0.
  if (command[1] == 'S' && parameter[0] == 0) {
    CommandError e = request();
    VF("MSG: Dome, goto result = "); VL(e);
    strcpy(reply,"0");
    if (e >= CE_SLEW_ERR_BELOW_HORIZON && e <= CE_SLEW_ERR_UNSPECIFIED) reply[0] = (char)(e - CE_SLEW_ERR_BELOW_HORIZON) + '1';
    if (e == CE_NONE) reply[0] = '0';
    *numericReply = false;
    *suppressFrame = true;
    *commandError = e;
  } else

  return false;

  return true;
}

#endif
