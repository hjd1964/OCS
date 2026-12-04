// -----------------------------------------------------------------------------------------------------------------
// Observatory dome commands

#include "Dome.h"

#ifdef DOME_PRESENT

bool Dome::command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError) {

  if (::park.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  if (home.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;
  if (goTo.command(reply, command, parameter, supressFrame, numericReply, commandError)) return true;

	if (command[0] == 'D') {
    // :DH#  Dome Halt motion
    //         Returns: nothing
    if (command[1] == 'H' && parameter[0] == 0) {
      dome.stop();
      *numericReply = false;
    } else

    // :DZ#  Dome Get Azimuth (0 to 360 degrees)
    //         Returns: D.D
    if (command[1] == 'Z' && parameter[0] == 0) {
      sprintF(reply, "%0.3f", dome.getAzimuth());
      *numericReply = false;
    } else

    #if AXIS2_DRIVER_MODEL != OFF
      // :DA#  Dome Get Altitude (0 to 90 degrees)
      //         Returns: D.D
      if (command[1] == 'A' && parameter[0] == 0) {
        sprintF(reply, "%0.3f", dome.getAltitude());
        *numericReply = false;
      } else

    #endif

    //  :DU#  Get Dome Status
    //         Returns: 'P' if parked, 'K' if parking, 'S' if slewing, 'H' if at Home, 'I' if idle
    if (command[1] == 'U' && parameter[0] == 0) {
      if (dome.isParked()) reply[0] = 'P'; else
      if (::park.state == PS_PARKING) reply[0] = 'K'; else
      if (dome.isSlewing()) reply[0] = 'S'; else
      if (dome.isHome()) reply[0] = 'H'; else
      reply[0] = 'I';
      reply[1] = 0;
      *numericReply = false;
    } else *commandError = CE_CMD_UNKNOWN;
	} else
  	return false;

  return true;
}

#endif
