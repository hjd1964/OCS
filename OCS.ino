/*
 * Title       Observatory-Control-System
 * by          Howard Dutton
 *
 * Copyright (C) 2012 to 2025 Howard Dutton
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * 
 *
 * Revision History, see GitHub
 *
 *
 * Author: Howard Dutton
 * http://www.stellarjourney.com
 * hjd1964@gmail.com
 *
 * Description
 *
 * General Purpose Observatory Control
 * with LX200 derived command set.
 *
 */

// Use tabs "Config..." to configure the OCS to your requirements

// Firmware version ----------------------------------------------------------------------------------------------------------------
#define FirmwareName                "OCS"
#define FirmwareVersionMajor        3
#define FirmwareVersionMinor        13     // minor version 00 to 99
#define FirmwareVersionPatch        "a"    // for example major.minor patch: 10.03c
#define FirmwareVersionConfig       2      // internal, for tracking configuration file changes

#include "src/Common.h"

#include "src/lib/tasks/OnTask.h"
#include "src/lib/watchdog/Watchdog.h"
#include "src/lib/nv/Nv.h"
#include "src/lib/sense/Sense.h"
#include "src/lib/analog/Analog.h"
#include "src/lib/gpioEx/GpioEx.h"

#include "src/Validate.h"

#include "src/observatory/Observatory.h"
#include "src/pages/chartJS/ChartJS.h"

#include "src/plugins/Plugins.config.h"

#if DEBUG_BUFFER == ON
  #include <TimeLib.h>
  uint32_t debugTimestamp() {
    return timeStatus() == timeNotSet ? 0 : (uint32_t)now();
  }
#endif

char ocsVersion[10];

#if DEBUG == PROFILER
  extern void profiler();
#endif

void sensesPoll() {
  sense.poll();
}

bool hasFileSystem = false;

void setup() {
  sprintf(ocsVersion, "%d.%02d%s", FirmwareVersionMajor, FirmwareVersionMinor, FirmwareVersionPatch);

  #if DEBUG_BUFFER == ON
    debugBuffer().enableStartupFilter();
    debugBuffer().setClock(debugTimestamp);
  #endif
  
  #if DEBUG != OFF && DEBUG_BUFFER != ON
    SERIAL_DEBUG.begin(SERIAL_DEBUG_BAUD);
    delay(2000);
  #endif

  DF("MSG: OCS, version "); DL(ocsVersion);
  DF("MSG: OCS, MCU "); DLF(MCU_STR);
  DF("MSG: OCS, pinmap "); DLF(PINMAP_STR);

  // start low level hardware
  VLF("MSG: Setup, HAL initalize");
  HAL_INIT();
  WIRE_INIT();
  analog.begin();

  if (!nv().init()) { DLF("ERR: Setup, NV device not found!"); }
  delay(2000);

  // start any file system
  #ifdef BUILTIN_SDCARD
    #if defined(SDCARD_CS_PIN) && SDCARD_CS_PIN == OFF
      #undef SDCARD_CS_PIN
    #endif
    #define SDCARD_CS_PIN BUILTIN_SDCARD
  #endif

  #if WEATHER_CHARTS == ON
    #ifdef ESP32
      hasFileSystem = FileSystem.begin(true);

      if (hasFileSystem) {
        VF("MSG: Setup, FatFS ");
        File dataFile = FileSystem.open(FS_PREFIX "Chart.js", FILE_READ);

        if (!dataFile) {
          VLF("didn't find Chart.js");
          File dataFile = FileSystem.open(FS_PREFIX "Chart.js", FILE_WRITE);
          if (dataFile) {
            VLF("MSG: Setup, writing FatFS Chart.js data");
            dataFile.print(ChartJS);
            dataFile.close();
          } else { DLF("ERR: Setup, error opening FatFS Chart.js file for write"); }
        } else {
          VLF("found Chart.js");
          dataFile.close();
        }

        FileSystem.end();
      } else { DLF("ERR: Setup, error opening FatFS"); }

      hasFileSystem = FileSystem.begin();
    #else
      #if defined(SDCARD_CS_PIN) && SDCARD_CS_PIN != OFF
        #if SD_CARD == ON
          hasFileSystem = FileSystem.begin(SDCARD_CS_PIN);
        #else
          pinModeEx2(SDCARD_CS_PIN, OUTPUT, HIGH);
        #endif
      #endif
    #endif

    if (hasFileSystem) {
      VLF("MSG: Setup, start FatFS success");
    } else {
      DLF("ERR: Setup, error opening FatFS");
    }
  #endif

  // start input sense monitor task
  if (tasks.add(10, 0, true, 7, sensesPoll, "Sensors")) {
    VLF("MSG: Setup, input sense monitor task started (10ms)");
  } else { DLF("ERR: Setup, input sense monitor task failed"); }

  // start observatory instance
  observatory.init(FirmwareName, FirmwareVersionMajor, FirmwareVersionMinor, FirmwareVersionPatch, FirmwareVersionConfig);

  // start the IP command channels
  #if OPERATIONAL_MODE != OFF
    #ifdef SERIAL_SIP
      SERIAL_SIP.begin(9999, 120L*1000L, true);
    #endif
    #ifdef SERIAL_PIP1
      #if OPERATIONAL_MODE == WIFI
        SERIAL_PIP1.begin(9996, 120L*1000L, true);
      #else
        SERIAL_PIP1.begin(9998, 120L*1000L, true);
      #endif
    #endif
    #ifdef SERIAL_PIP2
      SERIAL_PIP2.begin(9997, 120L*1000L, true);
    #endif
    #ifdef SERIAL_PIP3
      SERIAL_PIP3.begin(9998, 120L*1000L, true);
    #endif
  #endif

  // start any serial connection to OnStep
  #if OPERATIONAL_MODE != OFF
    #if SERIAL_CLIENT == ON
      SERIAL_IP.begin(9997, 8L*1000L);
    #endif
  #endif
  #ifdef SERIAL_UART
    SERIAL_UART.begin(SERIAL_UART_BAUD);
  #endif

  // start command channel tasks
  commandChannelInit();

  tasks.yield(500);

  // start any plugins
  #if PLUGIN1 != OFF
    PLUGIN1.init();
  #endif
  #if PLUGIN2 != OFF
    PLUGIN2.init();
  #endif
  #if PLUGIN3 != OFF
    PLUGIN3.init();
  #endif
  #if PLUGIN4 != OFF
    PLUGIN4.init();
  #endif
  #if PLUGIN5 != OFF
    PLUGIN5.init();
  #endif
  #if PLUGIN6 != OFF
    PLUGIN6.init();
  #endif
  #if PLUGIN7 != OFF
    PLUGIN7.init();
  #endif
  #if PLUGIN8 != OFF
    PLUGIN8.init();
  #endif

  // start task manager debug events
  #if DEBUG == PROFILER
    tasks.add(142, 0, true, 7, profiler, "Profilr");
  #endif

  #if DEBUG_BUFFER == ON && DEBUG == ON
    debugBuffer().endStartup();
  #endif
}

void loop() {
  tasks.yield();
  watchdog.reset();
}
