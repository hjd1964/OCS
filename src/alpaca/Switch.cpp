// -----------------------------------------------------------------------------------
// Alpaca Switch

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON && (defined(LIGHT_PRESENT) || defined(POWER_PRESENT))

#include <ArduinoJson.h>
#include "Alpaca.h"
#include "../libApp/relay/Relay.h"
#include "../observatory/lighting/Lighting.h"
#include "../observatory/power/Power.h"

#define LightORD -1
#define LightORR -2
#define LightORW -3
#define LightWRD -4
#define LightWRR -5
#define LightWRW -6

extern JsonDocument alpacaJsonDoc;
AlpacaConnection switchConnection;
int32_t maxSwitch = 0;
int32_t switchIdentifier[12];
char switchDescription[12][40];
char switchName[12][40];

static bool getSwitchId(int16_t &id) {
  String value = alpacaArgLowerCase("id");
  if (value.length() == 0 || value.length() > 6) return false;
  char text[7];
  value.toCharArray(text, sizeof(text));
  return convert.atoi2(text, &id, false) && id >= 0 && id < maxSwitch;
}

#ifdef LIGHT_PRESENT
static void lightOff(int32_t id) {
  LightLocation room = id >= LightORW ? LL_OBSERVING_ROOM : LL_WARM_ROOM;
  LightMode mode = lighting.get(room);
  if (((id == LightORD || id == LightWRD) && mode == LM_DIM_RED) ||
      ((id == LightORR || id == LightWRR) && mode == LM_RED) ||
      ((id == LightORW || id == LightWRW) && mode == LM_WHITE)) lighting.set(room, LM_OFF);
}
#endif

void findMaxSwitch() {
  maxSwitch = 0;
  #if POWER_DEVICE1_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE1_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device1 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE1_NAME);
    maxSwitch++;
  #endif
  #if POWER_DEVICE2_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE2_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device2 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE2_NAME);
    maxSwitch++;
  #endif
  #if POWER_DEVICE3_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE3_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device3 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE3_NAME);
    maxSwitch++;
  #endif
  #if POWER_DEVICE4_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE4_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device4 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE4_NAME);
    maxSwitch++;
  #endif
  #if POWER_DEVICE5_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE5_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device5 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE5_NAME);
    maxSwitch++;
  #endif
  #if POWER_DEVICE6_RELAY != OFF
    switchIdentifier[maxSwitch] = POWER_DEVICE6_RELAY;
    sstrcpy(switchDescription[maxSwitch], "Power Device6 Relay");
    sstrcpy(switchName[maxSwitch], POWER_DEVICE6_NAME);
    maxSwitch++;
  #endif
  #if LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightORD;
    sstrcpy(switchDescription[maxSwitch], "Lights ORD");
    sstrcpy(switchName[maxSwitch], "Observing Room Dark Red Lights");
    maxSwitch++;
  #endif
  #if LIGHT_ORR_RELAY != OFF || LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightORR;
    sstrcpy(switchDescription[maxSwitch], "Lights ORR");
    sstrcpy(switchName[maxSwitch], "Observing Room Red Lights");
    maxSwitch++;
  #endif
  #if LIGHT_ORW_RELAY != OFF || LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightORW;
    sstrcpy(switchDescription[maxSwitch], "Lights ORW");
    sstrcpy(switchName[maxSwitch], "Observing Room White Lights");
    maxSwitch++;
  #endif
  #if LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightWRD;
    sstrcpy(switchDescription[maxSwitch], "Lights WRD");
    sstrcpy(switchName[maxSwitch], "Warm Room Dark Red Lights");
    maxSwitch++;
  #endif
  #if LIGHT_WRR_RELAY != OFF || LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightWRR;
    sstrcpy(switchDescription[maxSwitch], "Lights WRR");
    sstrcpy(switchName[maxSwitch], "Warm Room Red Lights");
    maxSwitch++;
  #endif
  #if LIGHT_WRW_RELAY != OFF || LIGHT_STRIP_DATA_PIN != OFF
    switchIdentifier[maxSwitch] = LightWRW;
    sstrcpy(switchDescription[maxSwitch], "Lights WRW");
    sstrcpy(switchName[maxSwitch], "Warm Room White Lights");
    maxSwitch++;
  #endif
}

void alpacaSwitchConnected() {
  findMaxSwitch();
  switchConnection.handleConnected();
}

void alpacaSwitchMaxSwitch() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonDoc["Value"] = maxSwitch;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchCanWrite() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = true;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchGetSwitch() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  #ifdef LIGHT_PRESENT
    if (switchIdentifier[id] == LightORD) alpacaJsonDoc["Value"] = (lighting.get(LL_OBSERVING_ROOM) == LM_DIM_RED) ? true : false; else
    if (switchIdentifier[id] == LightORR) alpacaJsonDoc["Value"] = (lighting.get(LL_OBSERVING_ROOM) == LM_RED) ? true : false; else
    if (switchIdentifier[id] == LightORW) alpacaJsonDoc["Value"] = (lighting.get(LL_OBSERVING_ROOM) == LM_WHITE) ? true : false; else
    if (switchIdentifier[id] == LightWRD) alpacaJsonDoc["Value"] = (lighting.get(LL_WARM_ROOM) == LM_DIM_RED) ? true : false; else
    if (switchIdentifier[id] == LightWRR) alpacaJsonDoc["Value"] = (lighting.get(LL_WARM_ROOM) == LM_RED) ? true : false; else
    if (switchIdentifier[id] == LightWRW) alpacaJsonDoc["Value"] = (lighting.get(LL_WARM_ROOM) == LM_WHITE) ? true : false; else
  #endif
  alpacaJsonDoc["Value"] = relay.isOn(switchIdentifier[id]) ? true : false;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchGetSwitchDescription() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = switchDescription[id];
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchGetSwitchName() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = switchName[id];
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchGetSwitchValue() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  #ifdef LIGHT_PRESENT
    if (switchIdentifier[id] == LightORD) alpacaJsonDoc["Value"] = lighting.get(LL_OBSERVING_ROOM) == LM_DIM_RED ? 1.0 : 0.0; else
    if (switchIdentifier[id] == LightORR) alpacaJsonDoc["Value"] = lighting.get(LL_OBSERVING_ROOM) == LM_RED ? 1.0 : 0.0; else
    if (switchIdentifier[id] == LightORW) alpacaJsonDoc["Value"] = lighting.get(LL_OBSERVING_ROOM) == LM_WHITE ? 1.0 : 0.0; else
    if (switchIdentifier[id] == LightWRD) alpacaJsonDoc["Value"] = lighting.get(LL_WARM_ROOM) == LM_DIM_RED ? 1.0 : 0.0; else
    if (switchIdentifier[id] == LightWRR) alpacaJsonDoc["Value"] = lighting.get(LL_WARM_ROOM) == LM_RED ? 1.0 : 0.0; else
    if (switchIdentifier[id] == LightWRW) alpacaJsonDoc["Value"] = lighting.get(LL_WARM_ROOM) == LM_WHITE ? 1.0 : 0.0; else
  #endif
  alpacaJsonDoc["Value"] = relay.isOn(switchIdentifier[id]) ? 1.0 : 0.0;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchMaxSwitchValue() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = 1.0;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchMinSwitchValue() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = 0.0;
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchSetSwitch() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  String state = alpacaArgLowerCase("state");
  if (state.equals("true")) {
    #ifdef LIGHT_PRESENT
      if (switchIdentifier[id] == LightORD) lighting.set(LL_OBSERVING_ROOM, LM_DIM_RED); else
      if (switchIdentifier[id] == LightORR) lighting.set(LL_OBSERVING_ROOM, LM_RED); else
      if (switchIdentifier[id] == LightORW) lighting.set(LL_OBSERVING_ROOM, LM_WHITE); else
      if (switchIdentifier[id] == LightWRD) lighting.set(LL_WARM_ROOM, LM_DIM_RED); else
      if (switchIdentifier[id] == LightWRR) lighting.set(LL_WARM_ROOM, LM_RED); else
      if (switchIdentifier[id] == LightWRW) lighting.set(LL_WARM_ROOM, LM_WHITE); else
    #endif
    relay.on(switchIdentifier[id]);
  } else
  if (state.equals("false")) {
    #ifdef LIGHT_PRESENT
      if (switchIdentifier[id] < 0) lightOff(switchIdentifier[id]); else
    #endif
    relay.off(switchIdentifier[id]);
  } else {
    alpacaJsonFinish(InvalidValueException, InvalidValueMessage);
    return;
  }
  if (switchIdentifier[id] > 0) power.rememberState(switchIdentifier[id], state.equals("true"));
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchSetSwitchName() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaSwitchSetSwitchValue() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  String v = alpacaArgLowerCase("value");
  double requestedValue;
  if (!convert.atof2(v.c_str(), &requestedValue) || requestedValue < 0.0 || requestedValue > 1.0) {
    alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return;
  }
  int32_t value = round(requestedValue);
  if (value == 1) {
    #ifdef LIGHT_PRESENT
      if (switchIdentifier[id] == LightORD) lighting.set(LL_OBSERVING_ROOM, LM_DIM_RED); else
      if (switchIdentifier[id] == LightORR) lighting.set(LL_OBSERVING_ROOM, LM_RED); else
      if (switchIdentifier[id] == LightORW) lighting.set(LL_OBSERVING_ROOM, LM_WHITE); else
      if (switchIdentifier[id] == LightWRD) lighting.set(LL_WARM_ROOM, LM_DIM_RED); else
      if (switchIdentifier[id] == LightWRR) lighting.set(LL_WARM_ROOM, LM_RED); else
      if (switchIdentifier[id] == LightWRW) lighting.set(LL_WARM_ROOM, LM_WHITE); else
    #endif
    relay.on(switchIdentifier[id]);
  } else
  if (value == 0) {
    #ifdef LIGHT_PRESENT
      if (switchIdentifier[id] < 0) lightOff(switchIdentifier[id]); else
    #endif
    relay.off(switchIdentifier[id]);
  } else {
    alpacaJsonFinish(InvalidValueException, InvalidValueMessage);
    return;
  }
  if (switchIdentifier[id] > 0) power.rememberState(switchIdentifier[id], value == 1);
  alpacaJsonFinish(NoException, "");
}

void alpacaSwitchSwitchStep() {
  if (!alpacaJsonStart()) return;
  if (!switchConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  int16_t id;
  if (!getSwitchId(id)) { alpacaJsonFinish(InvalidValueException, InvalidValueMessage); return; }
  alpacaJsonDoc["Value"] = 1.0;
  alpacaJsonFinish(NoException, "");
}

#endif
