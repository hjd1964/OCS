// -----------------------------------------------------------------------------------------------------------------
// Observatory lighting
#include "Lighting.h"

#ifdef LIGHT_PRESENT

#include "../../lib/gpioEx/GpioEx.h"
#include "../../libApp/relay/Relay.h"

void Lighting::init() {
  #if LIGHT_STRIP_DATA_PIN != OFF
    #if defined(LIGHT_STRIP_3V3_POWER_PIN) && LIGHT_STRIP_3V3_POWER_PIN != OFF
      pinModeEx2(LIGHT_STRIP_3V3_POWER_PIN, OUTPUT, HIGH);
    #endif
    FastLED.addLeds LIGHT_STRIP_INIT (leds, LIGHT_STRIP_COUNT);
    for (int index = 0; index <= LIGHT_STRIP_COUNT - 1; index++) leds[index] = 0;
    FastLED.show();
  #endif
}

void Lighting::set(LightLocation location, LightMode mode) {

  #if LIGHT_STRIP_DATA_PIN != OFF
    constexpr int ObservingRoom[2] = LIGHT_STRIP_OR_RANGE;
    constexpr int WarmRoom[2] = LIGHT_STRIP_WR_RANGE;
    static_assert(ObservingRoom[0] >= 0 && ObservingRoom[0] <= ObservingRoom[1] && ObservingRoom[1] < LIGHT_STRIP_COUNT,
                  "Configuration (Config.h): LIGHT_STRIP_OR_RANGE must be ordered within 0..LIGHT_STRIP_COUNT-1.");
    static_assert(WarmRoom[0] >= 0 && WarmRoom[0] <= WarmRoom[1] && WarmRoom[1] < LIGHT_STRIP_COUNT,
                  "Configuration (Config.h): LIGHT_STRIP_WR_RANGE must be ordered within 0..LIGHT_STRIP_COUNT-1.");
    CRGB rgb;
    switch (mode) {
      case LM_OFF: rgb = 0x000000; break;
      case LM_DIM_RED: rgb = LIGHT_STRIP_DIM_RED; break;
      case LM_RED: rgb = LIGHT_STRIP_RED; break;
      case LM_WHITE: rgb = LIGHT_STRIP_WHITE; break;
    }
  #endif

  switch (location) {
    case LL_OBSERVING_ROOM:
      #if LIGHT_STRIP_DATA_PIN != OFF
        for (int index = ObservingRoom[0]; index <= ObservingRoom[1]; index++) leds[index] = rgb;
        FastLED.show();
      #endif
      #if LIGHT_ORW_RELAY != OFF
        if (mode == LM_WHITE) relay.on(LIGHT_ORW_RELAY); else relay.off(LIGHT_ORW_RELAY);
      #endif
      #if LIGHT_ORR_RELAY != OFF
        if (mode == LM_RED) relay.on(LIGHT_ORR_RELAY); else relay.off(LIGHT_ORR_RELAY);
      #endif
      observingRoomLightMode = mode;
    break;
    case LL_WARM_ROOM:
      #if LIGHT_STRIP_DATA_PIN != OFF
        for (int index = WarmRoom[0]; index <= WarmRoom[1]; index++) leds[index] = rgb;
        FastLED.show();
      #endif
      #if LIGHT_WRW_RELAY != OFF
        if (mode == LM_WHITE) relay.on(LIGHT_WRW_RELAY); else relay.off(LIGHT_WRW_RELAY);
      #endif
      #if LIGHT_WRR_RELAY != OFF
        if (mode == LM_RED) relay.on(LIGHT_WRR_RELAY); else relay.off(LIGHT_WRR_RELAY);
      #endif
      warmRoomLightMode = mode;
    break;
  }

  #if LIGHT_STRIP_POWER_RELAY != OFF
    if (!relay.isOn(LIGHT_STRIP_POWER_RELAY)) {
      observingRoomLightMode = LM_OFF;
      warmRoomLightMode = LM_OFF;
    }
  #endif
}

LightMode Lighting::get(LightLocation location) {
  LightMode relayLightMode = LM_OFF;

  #if LIGHT_STRIP_POWER_RELAY != OFF
    if (!relay.isOn(LIGHT_STRIP_POWER_RELAY)) {
      observingRoomLightMode = LM_OFF;
      warmRoomLightMode = LM_OFF;
    }
  #endif

  switch (location) {
    case LL_OBSERVING_ROOM:
      if (relay.isOn(LIGHT_ORR_RELAY)) relayLightMode = LM_RED;
      if (relay.isOn(LIGHT_ORW_RELAY)) relayLightMode = LM_WHITE;
      #if LIGHT_STRIP_DATA_PIN != OFF
        if (observingRoomLightMode > relayLightMode) return observingRoomLightMode;
      #endif
      return relayLightMode;
    break;
    case LL_WARM_ROOM:
      if (relay.isOn(LIGHT_WRR_RELAY)) relayLightMode = LM_RED;
      if (relay.isOn(LIGHT_WRW_RELAY)) relayLightMode = LM_WHITE;
      #if LIGHT_STRIP_DATA_PIN != OFF
        if (warmRoomLightMode > relayLightMode) return warmRoomLightMode;
      #endif
      return relayLightMode;
    break;
    default:
      return LM_OFF;
    break;
  }
}

Lighting lighting;

#endif
