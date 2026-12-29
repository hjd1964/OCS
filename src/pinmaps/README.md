# OCS pinmap definitions

Use the [controller hardware index](../../docs/hardware/README.md) to identify
your board and [Controller setup](../../docs/setup/controller.md) to select it.
These files define the mapping from OCS channel assignments to processor pins.

| File | Responsibility |
| --- | --- |
| [Models.h](Models.h) | Symbolic board selections. |
| [Pins.defaults.h](Pins.defaults.h) | Default relay, Sense, Analog, motor, and serial assignments. |
| [Pins.OCS12.h](Pins.OCS12.h) | Legacy and OCS1/OCS2 Mega connections. |
| [Pins.OCS3.h](Pins.OCS3.h) | OCS3 Teensy connections. |
| [Pins.OCS4.h](Pins.OCS4.h) | OCS4 Teensy connections. |
| [Pins.OCSE.h](Pins.OCSE.h) | ESP32-S DevKit-C connections. |
| [Pins.OCSES2.h](Pins.OCSES2.h) | ESP32-S2 DevKitM-1 connections. |
| [Pins.ESP32S3WROOM1.h](Pins.ESP32S3WROOM1.h) | Provisional YD-ESP32-23 ESP32-S3 WROOM-1 GPIO assignments. |
| [Pins.W5500EvbPico.h](Pins.W5500EvbPico.h) | W5500-EVB-Pico GPIO and reserved Ethernet pins. |
| [Validate.h](Validate.h) | Pinmap-selection validation. |

Check the selected pinmap, defaults, and feature overrides together. A channel
number is not necessarily a physical connector or processor pin number. Board
files also declare intended default storage and serial-port ownership.
The YD-ESP32-23 map is provisional; verify its assignments against the board
schematic and module variant before connecting equipment.

[Library index](../lib/README.md) | [Documentation home](../../docs/README.md)
