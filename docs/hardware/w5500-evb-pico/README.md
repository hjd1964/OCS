# W5500-EVB-Pico Setup

Select `PINMAP W5500_EVB_PICO` in `Config.h`. This pinmap is for the WIZnet
W5500-EVB-Pico with an RP2040 and on-board W5500 Ethernet, using
[Earle Philhower's Arduino-Pico core](https://github.com/earlephilhower/arduino-pico).
It is not the W55RP20 or W5500-EVB-Pico2 pinmap.

Install that core through Boards Manager using the
[Arduino-Pico installation instructions](https://arduino-pico.readthedocs.io/en/latest/install.html).
Select its WIZnet W5500-EVB-Pico board. The EEPROM, SPI and Wire libraries are
included with the core. Install the Arduino **Ethernet**, **ArduinoMDNS**
(when `MDNS_SERVER ON`) and **Time** libraries, plus the libraries for your
configured sensors or display.

The Arduino CLI board identifier is `rp2040:rp2040:wiznet_5500_evb_pico`.

Use `TIME_LOCATION_SOURCE NTP` for a controller without an external RTC, and
set `TIME_NTP_IP` in `Config.h`. The board has no battery-backed RTC.
Give each Ethernet controller a unique `MAC` setting.

## Pin assignments

Numbers below are RP2040 GPIO numbers, not physical header positions.

| OCS channel/function | GPIO |
| --- | --- |
| Relay 1 through 8 | GP6 through GP13, respectively |
| Sense 1, 2, 3, 4 | GP14, GP15, GP2, GP3 |
| Analog Sense 1, 2, 3 | GP26, GP27, GP28 |
| I2C SDA / SCL | GP4 / GP5 |
| Optional Serial B TX / RX | GP0 / GP1 (`Serial1`) |
| USB command channel | `Serial` |
| Spare | GP22; suitable for an optional SD-card chip select |

All other relay, sense and analog channels default to `OFF`. The board provides
bare 3.3V GPIO: add suitable relay drivers and input protection/level conversion.
The channel numbers describe connections to external hardware, not on-board relays.

Ethernet reserves GP16 (MISO), GP17 (CS), GP18 (clock), GP19 (MOSI), GP20
(reset) and GP21 (interrupt). OCS configures SPI0 and the Ethernet CS/reset pins
for this wiring. Do not assign those pins to other equipment. See
[WIZnet's board documentation](https://docs.wiznet.io/Product/Chip/Ethernet/W5500/w5500-evb-pico).

## Saved settings and optional storage

The default is 4 KB of flash-backed EEPROM with delayed commits; no external
EEPROM is required. See [Saved settings](../../maintain/settings.md#pico-flash-eeprom).
An external EEPROM or FRAM can still be selected with `NV_DRIVER`.

No SD card is fitted. Weather history/charts that require file storage need an
external SPI SD card. It can share GP16/18/19 with Ethernet and use GP22 as its
chip select (`SDCARD_CS_PIN 22` in `Extended.config.h`).

## Check the connected equipment

Check relay outputs, input indications, and movement with normal network and sensor activity before increasing dome speed. Assign dome axis pins explicitly: the generic defaults refer to relay channels that are absent from this eight-output pinmap.

Allow saved settings time to commit before removing power. For timer allocation and flash-related timing limits, see the [RP2040 reference](../../../src/lib/tasks/BACKENDS.md#rp2040).

[Documentation home](../../README.md)
