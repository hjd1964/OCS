# Controller hardware and board guides

Identify the controller revision and fitted processor before selecting `PINMAP`
or assigning channels. Then follow [Controller setup](../setup/controller.md)
to configure the network, clock, equipment panels, and firmware upload.

| Controller | `PINMAP` | Connection definitions or guide |
| --- | --- | --- |
| Legacy Mega2560 installation | `LEGACY` | [Mega pinmap](../../src/pinmaps/Pins.OCS12.h) |
| OCS V1 / V2, Mega1280 or Mega2560 | `OCS1` / `OCS2` | [OCS1/OCS2 pinmap](../../src/pinmaps/Pins.OCS12.h) |
| OCS V3, Teensy 3.5, 3.6, or 4.1 | `OCS3` | [OCS3 pinmap](../../src/pinmaps/Pins.OCS3.h) |
| OCS V4, Teensy 3.5, 3.6, or 4.1 | `OCS4` | [OCS4 pinmap](../../src/pinmaps/Pins.OCS4.h) |
| ESP32-S DevKit-C | `OCS_ESP1` | [ESP32 pinmap](../../src/pinmaps/Pins.OCSE.h) |
| ESP32-S2 DevKitM-1 | `OCS_ESP2` | [ESP32-S2 pinmap](../../src/pinmaps/Pins.OCSES2.h) |
| YD-ESP32-23 ESP32-S3 WROOM-1 board (provisional) | `ESP32_S3_WROOM1` | [ESP32-S3 pinmap](../../src/pinmaps/Pins.ESP32S3WROOM1.h) |
| WIZnet W5500-EVB-Pico, RP2040 | `W5500_EVB_PICO` | [Board setup and GPIO table](w5500-evb-pico/README.md) |

The pinmap files identify processor pins and shared connections. Use the actual
board's connector labels and wiring information when connecting equipment;
these definitions do not replace assembly instructions. General OCS information
is available on the [project website](http://www.stellarjourney.com/index.php?r=site/observatory_control).
The YD-ESP32-23 map is based on reported board labels and has not been checked
against a schematic or the exact WROOM-1 module variant. Verify it before
connecting anything.

Relay, Sense, and Analog assignments select numbered board channels. Dome
motor and home/limit settings can instead use pin names or raw pin assignments;
follow the relevant [equipment setup guide](../README.md#set-up-your-equipment).
Do not assign reserved network, serial, or bus pins to unrelated devices.

For custom hardware, begin with [pinmap definitions](../../src/pinmaps/README.md),
[Sense inputs](../setup/inputs.md), [Analog calibration](../setup/analog.md), and
[motor-driver wiring](../../src/lib/axis/motor/stepDir/WIRING.md).

[Documentation home](../README.md)
