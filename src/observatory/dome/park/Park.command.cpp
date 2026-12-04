// Dome park commands
#include "Park.h"

#ifdef DOME_PRESENT

bool Park::command(char *reply, char *command, char *parameter, bool *suppressFrame, bool *numericReply, CommandError *commandError) {
  UNUSED(reply);
  UNUSED(suppressFrame);
  UNUSED(numericReply);
  if (command[0] != 'D' || parameter[0] != 0) return false;

  // :DP#  Start parking; returns 1 on success, 0 on failure.
  if (command[1] == 'P') {
    CommandError e = request();
    if (e == CE_NONE) *commandError = CE_1; else { VF("MSG: Dome, park error "); VL(e); *commandError = e; }
  } else
  // :DQ#  Save the current park position; returns 1 on success, 0 on failure.
  if (command[1] == 'Q') {
    CommandError e = set();
    if (e == CE_NONE) *commandError = CE_1; else { VF("MSG: Dome, set park error "); VL(e); *commandError = e; }
  } else
  // :DR#  Restore parked operation; returns 1 on success, 0 on failure.
  if (command[1] == 'R') {
    CommandError e = restore();
    if (e == CE_NONE) *commandError = CE_1; else { VF("MSG: Dome, unpark error "); VL(e); *commandError = e; }
  } else return false;

  return true;
}

#endif
