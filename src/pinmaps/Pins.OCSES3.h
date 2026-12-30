// -------------------------------------------------------------------------------------------------
// Provisional pin map for a generic ESP32-S3 WROOM-1 carrier board
#pragma once

#if defined(ESP32) && defined(CONFIG_IDF_TARGET_ESP32S3)

#define OPERATIONAL_MODE        WIFI

// On dual-USB-C boards, GPIO19/20 are native USB and UART0 uses GPIO43 (TX)/44 (RX).
// GPIO0/3/45/46 are strapping pins.
// GPIO26-37 are left unused for flash/PSRAM compatibility.
// GPIO8/9 are reserved for the default I2C SDA/SCL pins.

// Serial A uses Arduino Serial. To enable both command ports, select USB CDC
// On Boot so Serial A uses native USB, and enable Serial B on UART0 (GPIO43/44).
#if SERIAL_B_BAUD_DEFAULT != OFF
  #if !defined(ARDUINO_USB_CDC_ON_BOOT) || !ARDUINO_USB_CDC_ON_BOOT
    #error "OCSES3 Serial B requires USB CDC On Boot enabled for Serial A."
  #endif
  #define SERIAL_B              Serial0
#endif

#ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN           8
#endif
#ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN           9
#endif

// Relay 1-12 outputs are ordered down each board header.
#define RELAY1_PIN              13
#define RELAY2_PIN              12
#define RELAY3_PIN              11
#define RELAY4_PIN              46  // Download mode strap; active-high relay, external pull-down
#define RELAY5_PIN               3  // JTAG strap; active-high relay, external pull-down; JTAG not supported
#define RELAY6_PIN              18
#define RELAY7_PIN               7
#define RELAY8_PIN              21
#define RELAY9_PIN              48  // May also be connected to an onboard LED
#define RELAY10_PIN             45  // Flash voltage strap; active-high relay, external pull-down; verify flash/eFuse configuration
#define RELAY11_PIN             41
#define RELAY12_PIN             42
#define RELAY13_PIN             14  // Default axis 1 step
#define RELAY14_PIN             15  // Default axis 1 direction
#define RELAY15_PIN             16  // Default axis 2 step
#define RELAY16_PIN             17  // Default axis 2 direction


// Digital inputs for sensing events
#define SENSE1_PIN              47
#define SENSE2_PIN              38
#define SENSE3_PIN              39
#define SENSE4_PIN              40
#define SENSE5_PIN               1  // Shared with Analog 3
#define SENSE6_PIN               2  // Shared with Analog 4
#define SENSE7_PIN               4  // Shared with Analog 5
#define SENSE8_PIN               5  // Shared with Analog 6

// Analog inputs
#define ASENSE1_PIN              6
#define ASENSE2_PIN             10
#define ASENSE3_PIN              1  // Shared with Sense 5
#define ASENSE4_PIN              2  // Shared with Sense 6
#define ASENSE5_PIN              4  // Shared with Sense 7
#define ASENSE6_PIN              5  // Shared with Sense 8

#else
#error "OCS_ESP3 pinmap requires an ESP32-S3 processor!"
#endif
