// -------------------------------------------------------------------------------------------------
// Provisional pin map for a generic ESP32-S3 WROOM-1 carrier board
#pragma once

#if defined(ESP32) && defined(CONFIG_IDF_TARGET_ESP32S3)

#define OPERATIONAL_MODE        WIFI

// On dual-USB-C boards, GPIO19/20 are native USB and UART0 uses GPIO43 (TX)/44 (RX).
// GPIO0/3/45/46 are strapping pins.
// GPIO26-37 are left unused for flash/PSRAM compatibility.
// GPIO8/9 are reserved for the default I2C SDA/SCL pins.

#ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN           8
#endif
#ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN           9
#endif

// Digital outputs for switching relays
#define RELAY1_PIN              7
#define RELAY2_PIN              11
#define RELAY3_PIN              12
#define RELAY4_PIN              13
#define RELAY9_PIN              18
#define RELAY10_PIN             21

// Dedicated step/dir outputs for the two bare-board dome test axes.
#define AXIS1_STEP_PIN          14
#define AXIS1_DIR_PIN           15
#define AXIS2_STEP_PIN          16
#define AXIS2_DIR_PIN           17

// Digital inputs for sensing events
#define SENSE1_PIN              47
#define SENSE2_PIN              38
#define SENSE3_PIN              39
#define SENSE4_PIN              40
#define SENSE5_PIN              41
#define SENSE6_PIN              42

// ADC1 inputs remain available while WiFi is active.
#define ASENSE1_PIN             1
#define ASENSE2_PIN             2
#define ASENSE3_PIN             4
#define ASENSE4_PIN             5
#define ASENSE5_PIN             6
#define ASENSE6_PIN             10

#else
#error "OCS_ESP3 pinmap requires an ESP32-S3 processor!"
#endif
