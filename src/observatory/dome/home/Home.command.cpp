// Dome home commands
#include "Home.h"

#ifdef DOME_PRESENT

bool Home::command(char *reply, char *command, char *parameter, bool *suppressFrame, bool *numericReply, CommandError *commandError) {
  UNUSED(reply);
  UNUSED(suppressFrame);
  if (command[0] != 'D' || parameter[0] != 0) return false;

  // :DC#  Find Home; returns nothing.
  if (command[1] == 'C') {
    *commandError = request();
    *numericReply = false;
  } else
  // :DF#  Reset Home at the current physical position; returns nothing.
  if (command[1] == 'F') {
    *commandError = reset();
    *numericReply = false;
  } else return false;

  return true;
}

#endif
