// -----------------------------------------------------------------------------------------------------------------
// Observatory power (relay) commands

#include "Power.h"

#include "../../lib/convert/Convert.h"
#include "../../lib/nv/Nv.h"
#include "../../libApp/relay/Relay.h"

bool Power::command(char reply[], char command[], char parameter[], bool *supressFrame, bool *numericReply, CommandError *commandError) {
  UNUSED(supressFrame);

  if (command[0] == 'G') {
    //  :GRn#  Get Relay n state
    //         Example: :GR1#
    //         Returns: ON# or OFF#; PWM and delayed-off states report ON#.
    // Leave :GR# and :GRN# for the weather command handler.
    if (command[1] == 'R' && parameter[0] != 0 && strcmp(parameter, "N") != 0) {
      int16_t r;
      if (strlen(parameter) > 2 || !convert.atoi2(parameter, &r, false)) *commandError = CE_PARAM_FORM; else
      if (r >= 1 && r <= RELAYS_MAX) {
        if (!relay.isOn(r)) strcpy(reply, "OFF"); else
        if (relay.isOn(r)) strcpy(reply, "ON"); else
        if (relay.isOnDelayedOff(r)) strcpy(reply, "DELAY"); else strcpy(reply, "?");
        *numericReply = false;
      } else *commandError = CE_PARAM_RANGE;
    } else return false;
  } else

  if (command[0] == 'S') {
    //  :SRn,[state]#  Set Relay n [state] = ON, OFF, DELAY, n (pwm 0 to 10)
    //         Example: :SR1,ON#
    //         Returns: 1 on success
    if (command[1] == 'R') {
      char *separator = strchr(parameter, ',');
      if (separator == nullptr || separator - parameter < 1 || separator - parameter > 2) {
        *commandError = CE_PARAM_FORM;
        return true;
      }
      char relayNumber[3] = "";
      memcpy(relayNumber, parameter, separator - parameter);
      int16_t r;
      if (!convert.atoi2(relayNumber, &r, false)) *commandError = CE_PARAM_FORM; else
      if (r >= 1 && r <= RELAYS_MAX) {
        String ws = String(separator + 1);
        if (ws.equals("DELAY")) relay.onDelayedOff(r, 30); else
        if (ws.equals("ON"))    { relay.on(r); rememberState(r, true); } else
        if (ws.equals("OFF"))   { relay.off(r); rememberState(r, false); } else
        if (ws.length() == 1 && ws[0] >= '0' && ws[0] <= '9') {
          int j = ws[0] - '0';
          relay.power(r, j*10);
        } else
        if (ws == "10") {
          relay.power(r, 100);
        } else
        *commandError = CE_PARAM_FORM;
      } else *commandError = CE_PARAM_RANGE;
    } else return false;
  } else

  #ifdef LIGHT_PRESENT
    //  :IL#  get Light relay #defines
    //         Returns: 8,9,10,-1,12#, LIGHT_WRW_RELAY,LIGHT_WRR_RELAY,LIGHT_ORW_RELAY,LIGHT_ORR_RELAY,
    //                                ,LIGHT_OUTSIDE_RELAY, -1 for undefined light
    if (command[0] == 'I' && command[1] == 'L' && parameter[0] == 0) {
      sprintf(reply, "%i,%i,%i,%i,%i", LIGHT_WRW_RELAY, LIGHT_WRR_RELAY,
                                        LIGHT_ORW_RELAY, LIGHT_ORR_RELAY, LIGHT_OUTSIDE_RELAY);
      *numericReply = false;
    } else
  #endif

  #ifdef POWER_PRESENT
    //  :Ip#  get Power relay #defines
    //        Returns: 1,2,3,-1,5,6#, POWER_DEVICE1_RELAY,POWER_DEVICE2_RELAY,POWER_DEVICE3_RELAY,
    //                                POWER_DEVICE4_RELAY,POWER_DEVICE5_RELAY,POWER_DEVICE6_RELAY
    //                                -1 for undefined power device
    if (command[0] == 'I' && command[1] == 'p' && parameter[0] == 0) {
      sprintf(reply, "%i,%i,%i,%i,%i,%i", POWER_DEVICE1_RELAY, POWER_DEVICE2_RELAY, POWER_DEVICE3_RELAY,
                                          POWER_DEVICE4_RELAY, POWER_DEVICE5_RELAY, POWER_DEVICE6_RELAY);
      *numericReply = false;
    } else

    //  :Ipn# get configured power device name; names exist for devices 1..6
    //        Example:  :Ip1#
    //        Returns:  name (up to 39 characters) followed by #, or 0 for an invalid device number
    if (command[0] == 'I' && command[1] == 'p' && parameter[1] == 0) {
      int16_t r;
      if (!convert.atoi2(parameter, &r, false)) *commandError = CE_PARAM_FORM; else
      if (r >= 1 && r <= 6) {
        if (r == 1) {
          sstrcpyex(reply, POWER_DEVICE1_NAME, 40);
        } else if (r == 2) {
          sstrcpyex(reply, POWER_DEVICE2_NAME, 40);
        } else if (r == 3 ) {
          sstrcpyex(reply, POWER_DEVICE3_NAME, 40);
        } else if (r == 4) {
          sstrcpyex(reply, POWER_DEVICE4_NAME, 40);
        } else if (r == 5) {
          sstrcpyex(reply, POWER_DEVICE5_NAME, 40);
        } else if (r == 6) {
          sstrcpyex(reply, POWER_DEVICE6_NAME, 40);
        }
        *numericReply = false;
      } else *commandError = CE_PARAM_RANGE;
    } else
  #endif

  return false;
  
  return true;
}

void Power::rememberState(int relayNum, bool state) {
  UNUSED(relayNum);
  UNUSED(state);

  #if POWER_DEVICE1_RELAY != OFF && POWER_DEVICE1_MEMORY != OFF
    if (relayNum == POWER_DEVICE1_RELAY) nv().kv().put("POWER_DEVICE1", (uint8_t)state);
  #endif
  #if POWER_DEVICE2_RELAY != OFF && POWER_DEVICE2_MEMORY != OFF
    if (relayNum == POWER_DEVICE2_RELAY) nv().kv().put("POWER_DEVICE2", (uint8_t)state);
  #endif
  #if POWER_DEVICE3_RELAY != OFF && POWER_DEVICE3_MEMORY != OFF
    if (relayNum == POWER_DEVICE3_RELAY) nv().kv().put("POWER_DEVICE3", (uint8_t)state);
  #endif
  #if POWER_DEVICE4_RELAY != OFF && POWER_DEVICE4_MEMORY != OFF
    if (relayNum == POWER_DEVICE4_RELAY) nv().kv().put("POWER_DEVICE4", (uint8_t)state);
  #endif
  #if POWER_DEVICE5_RELAY != OFF && POWER_DEVICE5_MEMORY != OFF
    if (relayNum == POWER_DEVICE5_RELAY) nv().kv().put("POWER_DEVICE5", (uint8_t)state);
  #endif
  #if POWER_DEVICE6_RELAY != OFF && POWER_DEVICE6_MEMORY != OFF
    if (relayNum == POWER_DEVICE6_RELAY) nv().kv().put("POWER_DEVICE6", (uint8_t)state);
  #endif
}

Power power;
