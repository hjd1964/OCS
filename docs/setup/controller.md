# Controller Setup

Use this guide to get OCS onto your network, set its clock, and open its control
page. You will then configure the equipment connected to your board.

## Select your board

Identify your controller using the [hardware index](../hardware/README.md).
Open `OCS.ino` in the Arduino IDE and edit [Config.h](../../Config.h). Set
`PINMAP` to match your controller:

| Controller | `PINMAP` |
| --- | --- |
| Legacy Mega2560 installation | `LEGACY` |
| OCS V1 or V2 | `OCS1` or `OCS2` |
| OCS V3 or V4 | `OCS3` or `OCS4` |
| OCS ESP32-S DevKit-C | `OCS_ESP1` |
| OCS ESP32-S2 DevKitM-1 | `OCS_ESP2` |
| YD-ESP32-23 ESP32-S3 WROOM-1 board (provisional) | `ESP32_S3_WROOM1` |
| WIZnet W5500-EVB-Pico (RP2040) | `W5500_EVB_PICO` |

`OFF` leaves the board unselected. Follow [Pico setup](../hardware/w5500-evb-pico/README.md) if
using that board. For ESP32, the documented core choices are 2.0.17 or 3.3.12;
see [shared PWM settings](../reference/controller-services.md#shared-pwm-settings)
if you need to change PWM range or frequency.

Relay, Sense, and Analog assignments in OCS select numbered board channels.
Use the board's connector labels and wiring information when assigning them.
The YD-ESP32-23 map is provisional; verify it against the board schematic and
exact module variant before connecting equipment.

## Connect to your network

Edit the network options in [Extended.config.h](../../Extended.config.h):

| Connection | What to set |
| --- | --- |
| Ethernet | Give the controller a unique `MAC`; use `STA_DHCP_ENABLED true` for an automatically assigned address. |
| WiFi station | Set `STA_ENABLED true`, `STA_SSID`, and `STA_PASSWORD`; choose DHCP or a fixed address. |
| Fixed address | Set `STA_DHCP_ENABLED false`, then enter `STA_IP_ADDR`, `STA_GW_ADDR`, and `STA_SN_MASK` for your network. |
| Optional WiFi access point | Configure `AP_ENABLED`, `AP_PASSWORD`, and `AP_IP_ADDR`. |

Set `HOST_NAME` to the name you want for this controller. After uploading,
connect Ethernet or join the configured WiFi network and open the controller's
IP address in a browser. Allow Ethernet time to obtain its address.

If an updated controller keeps its old address, check
[Saved settings](../maintain/settings.md) before changing more network options.

## Time and communications

Choose `TIME_LOCATION_SOURCE` in `Config.h`:

| Time source | Setup |
| --- | --- |
| Network time (`NTP`) | Set `TIME_NTP_IP` to the time server used by your installation. |
| GPS (`GPS`) | Follow [GPS connection setup](connections.md#connect-a-gps-receiver). |
| Battery-backed clock | Select the supported RTC fitted to your controller. Check its battery and saved UTC time. |

Set `TIME_ZONE` for your site and choose `TIME_DISPLAY`. `STD` displays local
standard time; `UT1` displays universal time. Daylight-saving changes are not
automatic. Confirm the displayed date and time after startup, especially before
enabling scheduled roof closing.

If an RTC reports a time-source error, check its battery and set UTC using the
[set-time command](../reference/commands.md#controller-and-inputs).
A GPS receiver needs a clear sky view and time to obtain a valid fix; allow
for the default two-minute stabilization wait. Clock retry and validation
details are in the [controller reference](../reference/controller-services.md#clock-validation-and-acquisition).

Normal browser use does not require another serial connection. If you need a
computer command port or a mount connection for park-before-close, follow
[Serial connections](connections.md).

## Enable the panels you will use

Set the corresponding options in `Config.h` to `ON`: `STAT`, `POWER`, `LIGHT`,
`WEATHER`, `THERMOSTAT`, `ROOF`, and/or `DOME`. Assign the actual equipment using
the [setup guides](../README.md#set-up-your-equipment). Leave unused assignments
`OFF` and avoid using the same output for unrelated equipment.

Choose `DISPLAY_LANGUAGE` for display units and `COLORS_DARK_THEME` for the
website theme. `CAMERA_WEBPAGE` can add a link to your camera page.

For an Alpaca installation on Wi-Fi or supported W5500 Ethernet, set
`ASCOM_ALPACA_SERVER ON`. Clients can discover OCS over IPv4 UDP port 32227
(override `ALPACA_DISCOVERY_PORT` in `Config.h` if necessary), or connect
directly to HTTP port 10000. This disables the network ASCII command listeners;
USB serial commands remain available. If you use several
OCS controllers, assign unique Alpaca device IDs to each controller and retain
those IDs during updates. For each additional controller, generate four new UUIDs
and set `ALPACA_ID_SAFETY`, `ALPACA_ID_WEATHER`, `ALPACA_ID_SWITCH`, and
`ALPACA_ID_DOME` in `Config.h`. Keep these unchanged across later uploads.
For HTTP methods and client-slot limits, see
[Alpaca client behavior](../reference/controller-services.md#alpaca-client-behavior).

## Build, upload, and make the first checks

1. Save your configuration files and select the matching board and upload port
   in the Arduino IDE. Install the libraries required by your selected hardware
   and sensors. The [Pico guide](../hardware/w5500-evb-pico/README.md) lists that board's libraries.
2. Verify the sketch, then upload it. Resolve any configuration error before
   connecting equipment for a movement test.
3. Open the website. Confirm its clock, enabled panels, and connected sensor
   readings.
4. Follow each equipment guide to check outputs, switches, movement direction,
   and Stop. Complete these checks before enabling automatic actions.
5. Restart OCS and confirm network access and the settings you expect to keep.
   Keep copies of both configuration files for future updates.

## If setup does not work

| Problem | Check first |
| --- | --- |
| The firmware will not build | Board selection, required libraries, and the first configuration error. |
| The website cannot be reached | Network connection, controller address, and any previously saved network settings. |
| A panel is missing | Its `ON` setting and the equipment assignments in `Config.h`. |
| The clock is wrong or unset | Time source, network/GPS/RTC connection, `TIME_ZONE`, and RTC battery. |
| A channel does not respond | The selected pinmap, connector number, and whether another feature uses that channel. |

Continue with your [equipment setup guide](../README.md#set-up-your-equipment),
then complete the [startup checks](../operate/startup.md). For an existing
installation, follow [backup and update steps](../maintain/settings.md) first.

[Documentation home](../README.md)
