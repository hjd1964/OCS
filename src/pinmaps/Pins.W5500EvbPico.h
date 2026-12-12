// -------------------------------------------------------------------------------------------------
// Pin map for the WIZnet W5500-EVB-Pico (RP2040), using Earle Philhower's Arduino-Pico core.
// Board wiring: https://docs.wiznet.io/Product/Chip/Ethernet/W5500/w5500-evb-pico
#pragma once

// Intended NV_DEFAULT storage: NV_PICO (Arduino-Pico flash EEPROM emulation).

#if !defined(ARDUINO_ARCH_RP2040) || defined(PICO_RP2350) || defined(__MBED__)
  #error "W5500_EVB_PICO requires the RP2040 Arduino-Pico core (Earle Philhower)."
#endif

#include <SPI.h> // bundled with Arduino-Pico: https://github.com/earlephilhower/arduino-pico/tree/master/libraries/SPI

#define OPERATIONAL_MODE ETHERNET_W5500

// USB Serial is SERIAL_A. Optional SERIAL_B uses UART0: GP0 TX, GP1 RX.
#if SERIAL_B_BAUD_DEFAULT != OFF
  #define SERIAL_B Serial1
#endif

// I2C0: GP4 SDA, GP5 SCL. These pins remain available for RTCs, sensors and expanders.
#ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN 4
#endif
#ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN 5
#endif

// Fixed on-board W5500 wiring. GP21 is INTn, reserved even though polling does not use it.
#define ETHERNET_CS_PIN 17
#define ETHERNET_RESET_PIN 20

// Select SPI0 pins before either Ethernet or an optional SD card starts the bus.
// Deassert the W5500 first so an SD card can safely initialize before Ethernet.
#undef HAL_INIT
#define HAL_INIT() do { \
  HAL_FAST_TICKS_INIT(); \
  pinModeEx2(ETHERNET_CS_PIN, OUTPUT, HIGH); \
  SPI.setRX(16); SPI.setSCK(18); SPI.setTX(19); \
} while (0)

// Bare 3.3V GPIO outputs: use external relay drivers/modules, not relay coils directly.
#define RELAY1_PIN 6
#define RELAY2_PIN 7
#define RELAY3_PIN 8
#define RELAY4_PIN 9
#define RELAY5_PIN 10
#define RELAY6_PIN 11
#define RELAY7_PIN 12
#define RELAY8_PIN 13

// Digital inputs; no on-board protection or level conversion is provided.
#define SENSE1_PIN 14
#define SENSE2_PIN 15
#define SENSE3_PIN 2
#define SENSE4_PIN 3

// External analog inputs, 0 to 3.3V. GP29 is the on-board VSYS measurement, not a header input.
#define ASENSE1_PIN 26
#define ASENSE2_PIN 27
#define ASENSE3_PIN 28

// GP22 is spare (for example, optional SDCARD_CS_PIN). Unassigned channels default to OFF.
