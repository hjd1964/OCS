// -------------------------------------------------------------------------------------------------
// Loads pinmap model for current configuration
#pragma once

#if PINMAP == LEGACY
  #define PINMAP_STR "Legacy pinmap"
  #include "Pins.OCS12.h"
#elif PINMAP == OCS1
  #define PINMAP_STR "OCS1 board pinmap"
  #include "Pins.OCS12.h"
#elif PINMAP == OCS2
  #define PINMAP_STR "OCS2 board pinmap"
  #include "Pins.OCS12.h"
#elif PINMAP == OCS3
  #define PINMAP_STR "OCS3 board pinmap"
  #include "Pins.OCS3.h"
#elif PINMAP == OCS4
  #define PINMAP_STR "OCS4 board pinmap"
  #include "Pins.OCS4.h"
#elif PINMAP == OCS_ESP1
  #define PINMAP_STR "OCS_ESP1 board pinmap (ESP32-S DevKitC)"
  #include "Pins.OCSE.h"
#elif PINMAP == OCS_ESP2
  #define PINMAP_STR "OCS_ESP2 board pinmap (ESP32-S2 DevKitM-1)"
  #include "Pins.OCSES2.h"
#elif PINMAP == ESP32_S3_WROOM1
  #define PINMAP_STR "OCS_ESP3 board pinmap (ESP32-S3 DevKitC-1)"
  #include "Pins.ESP32S3WROOM1.h"
#elif PINMAP == W5500_EVB_PICO
  #define PINMAP_STR "W5500-EVB-Pico board pinmap"
  #include "Pins.W5500EvbPico.h"
#else
  #define PINMAP_STR "Unknown"
#endif

// all unassigned pins OFF
#include "Pins.defaults.h"

#include "Validate.h"
