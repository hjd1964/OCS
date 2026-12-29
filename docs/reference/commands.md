# OCS Command Reference

Use these commands from a serial terminal or control software connected to OCS.
Commands are case-sensitive and available for the equipment enabled in your
firmware. Replace placeholders such as `n`, `p`, `mode`, and `angle` with actual values.

## Protocol

Send ASCII commands as `:command#`, for example `:IN#`. Spaces and line endings
are ignored. Keep each request to 79 ASCII characters or fewer, including its
framing. Oversized requests are discarded through their terminating `#`
without a reply. Start by sending `:IN#`; a reply such as `3.13a#` identifies
the firmware.

Replies shown below include their terminator:

- Text and measurement replies normally end with `#`.
- Boolean replies are a single `1` for success or `0` for failure, without `#`.
- Some motion commands send no reply. Poll their status command for progress.
- Dome goto/sync use a separate result convention: `0` means success.

Commands use configured serial channels and, when enabled, IP command servers
on TCP ports 9998/9999 for Ethernet or 9996 through 9999 for Wi-Fi. Each port supports
a separate persistent command connection, which closes after two minutes of inactivity.
ASCOM Alpaca uses its own HTTP API, separate from this command protocol.

See [Serial connections](../setup/connections.md) for port selection and conflicts.
OnStepX's mount, focuser, and generic axis service commands are not added to
OCS by the presence of shared library code; use the commands documented here.

## Controller and inputs

| Command | Reply | Meaning |
| --- | --- | --- |
| `:IN#` | Version, such as `3.13a#` | Firmware version. |
| `:IP#` | `OCS#` | Product name. |
| `:IT#` | `pre,post#` | Configured roof interlock delays in seconds. |
| `:GAn#` | Input level, nominally 0-1023, or NaN text, followed by `#` | Analog input; `n` is `1`-`9` or `A`-`F` for channels 1-15. Unavailable inputs return NaN text; invalid channel selectors return `0`. |
| `:GSn#` | `ON#` or `OFF#` | Digital sense input, `n` = 1-6. |
| `:GP#` | `OK#`, `OUT#`, or `N/A#` | Mains sense status; `N/A` means no mains sense is configured. |
| `:Gs#` | `SAFE#` or `UNSAFE#` | Observatory safety status. |
| `:GXNW#` | `status,active,address#` | Wi-Fi status code, Wi-Fi manager active flag (0 or 1), and station IPv4 address; available on Wi-Fi builds. |
| `:GX9F#` | Integer degrees C followed by `#`, or `0` if unavailable | Internal MCU temperature. |
| `:SUMM/DD/YYYY,HH:MM:SS#` | `1` or `0` | Set UTC using the configured time/location source; accepted years are 2022-3000, or 2022-2099 for SD3031. |
| `:SW#` | `Rebooting in a few seconds...#`, or `0` | Watchdog reboot; requires `WATCHDOG` enabled and refuses while roof/dome motion is active. |
| `:SBn#` | `1` at the old baud rate, or `0` if invalid | Change the command channel baud rate. |

For `:SBn#`, selectors `0` through `9` map to 115200, 56700, 38400, 28800,
19200, 14400, 9600, 4800, 2400, and 1200 baud respectively. Use exactly one
selector digit; invalid input returns `0` and leaves the baud rate unchanged.

For `:SU...#`, enter a real calendar date and a time from `00:00:00` through
`23:59:59`, using digits and the exact separators shown above. Invalid input
returns `0` and leaves the clock unchanged. Detected RTC update failures also
return `0`.

Analog full scale depends on the board. Use a configured channel with a valid
reading. Although configuration supports 16 channels, this
command has no encoding for channel 16. See [Analog inputs](../setup/analog.md).

## Relays and power

| Command | Reply | Meaning |
| --- | --- | --- |
| `:GRn#` | `ON#` or `OFF#` | Relay state, `n` = 1-18; PWM and delayed-off states report `ON`. |
| `:SRn,ON#` | `1` or `0` | Turn relay `n` on. |
| `:SRn,OFF#` | `1` or `0` | Turn relay `n` off. |
| `:SRn,DELAY#` | `1` or `0` | Turn relay `n` on with a 30-second delayed off. |
| `:SRn,p#` | `1` or `0` | Set relay power; integer `p` = 0-10 means 0-100% in 10% steps. |
| `:Ip#` | Six comma-separated relay numbers followed by `#` | Power-device relay assignments; requires configured power devices. |
| `:Ipn#` | Device name (up to 39 characters) followed by `#`, or `0` for an invalid device number | Configured power-device name, `n` = 1-6; requires configured power devices. |
| `:IL#` | Five comma-separated relay numbers followed by `#` | Warm white, warm red, observing white, observing red, and outside light relays; requires configured lighting. |

Relay numbers refer to board relay channels, while `:Ipn#` uses the logical
power-device number. An assignment of `-1` means that output is not configured.
For `:GRn#` and `:SRn,state#`, use one or two digits for the relay number, from
1 to 18. Invalid numbers return `0` without reading or changing an output.

## Lighting

Requires lighting configured in Config.h; see [Lighting](../setup/lighting.md).

| Command | Reply | Meaning |
| --- | --- | --- |
| `:GLW#` | `OFF#`, `DIM#`, `RED#`, or `WHITE#` | Warm-room light mode. |
| `:GLO#` | Same modes | Observing-room light mode. |
| `:SLW,mode#` | `1` or `0` | Set warm-room mode. |
| `:SLO,mode#` | `1` or `0` | Set observing-room mode. |

`mode` is `OFF`, `DIM`, `RED`, or `WHITE`. `DIM` selects dim red for a configured
LED strip; the resulting physical output depends on the lighting hardware.

## Thermostat

Requires a configured thermostat; each setpoint command also requires its
corresponding relay. See [Thermostat setup](../setup/thermostat.md).

| Command | Reply | Meaning |
| --- | --- | --- |
| `:GH#` | Decimal degrees C followed by `#` | Heating setpoint; zero disables heating. |
| `:SHn#` | `1` or `0` | Set heating: 0 disables, values above 0 through 40 set degrees C; decimals allowed. |
| `:GV#` | Decimal degrees C followed by `#` | Cooling/ventilation setpoint; zero disables cooling. |
| `:SCn#` | `1` or `0` | Set cooling: 0 disables, values above 0 through 40 set degrees C; decimals allowed. |
| `:GD#` | Integer percent followed by `#` | Dehumidifying setpoint; zero disables dehumidifying. |
| `:SDn#` | `1` or `0` | Set dehumidifying: 0 disables, 1-80 sets percent relative humidity. |
| `:GT#` | `temperature,humidity#` | Inside temperature in degrees C and relative humidity in percent, each to one decimal place. |
| `:It#` | `heat,cool,humidity#` | Relay assignments; `-1` means not configured. |

For example, `:SH21.5#` sets heating to 21.5 degrees C. Setpoint changes are saved
and restored after restart. Temperature replies include up to six decimal
places, with trailing zeros omitted. Humidity commands use whole percentages.
The website rounds temperature setpoints to whole degrees C or F for display.
Missing, malformed, or out-of-range values return `0` and leave the setpoint
and relay unchanged.
Invalid sensor readings may appear as NaN text.

## Weather

Requires configured weather sensors. NaN means no usable reading is available.
See [Weather setup](../setup/weather.md) for sensor selection and thresholds.

| Command | Reply | Meaning |
| --- | --- | --- |
| `:G1#` | One decimal place followed by `#` | Outside temperature, degrees C. |
| `:G2#` | One decimal place followed by `#` | Sky infrared temperature, degrees C. |
| `:G3#` | One decimal place followed by `#` | Averaged sky differential temperature, degrees C. |
| `:GS#` | Same as `:G3#` | Averaged sky differential temperature. |
| `:Gb#` | One decimal place followed by `#` | Absolute barometric pressure, mbar; not sea-level compensated. |
| `:GC#` | Description followed by `#` | Cloud-cover description. |
| `:Gh#` | One decimal place followed by `#` | Relative humidity, percent. |
| `:GQ#` | One decimal place followed by `#` | Sky brightness, mag/arcsec squared. |
| `:GQC#` | `state,samples,dark0,dark1,zeroPoint#` | TSL2591 calibration. Dark capture state: 0 idle, 1 running, 2 complete and saved, 3 failed. Offsets are High gain / 100 ms counts. |
| `:SQD#` | `1` or `0` | Start asynchronous 16-frame TSL2591 dark capture with the sensor completely covered. Poll `:GQC#` for completion. |
| `:SQn#` | `1` or `0` | Assign reference brightness `n` in mag/arcsec squared to the latest valid TSL2591 sky reading and save its zero point. Example: `:SQ21.5#`. |
| `:GR#` | `1#`, `2#`, or `3#` | Rain, warning, or dry respectively. |
| `:GW#` | `OK#`, `HIGH#`, or platform NaN text followed by `#` | Wind compared with the configured threshold. |
| `:Gw#` | Rounded integer or platform NaN text, followed by `#` | Wind speed, km/h; NaN means no usable reading. |
| `:IW#` | `wind,sky#` | Configured wind-speed and safe sky-differential thresholds; `N/A` for a disabled sensor. |

Sensor names are available with `:G1N#`, `:G2N#`, `:GbN#`, `:GhN#`, `:GQN#`,
`:GRN#`, and `:GwN#`. Each returns a name followed by `#`.

The calibration commands require `WEATHER_SENSOR_SKYQ_TSL2591`. OCS saves
successful dark and sky calibrations in NV and restores them at startup.
After dark capture, uncover the sensor and wait for a new sky acquisition
before assigning the reference; a covered sample cannot serve as a reference.
See [the calibration procedure](../setup/weather.md#sky-quality-and-charts).

## Roof or shutter

Requires configured roof/shutter controls; see [Roof setup](../setup/roof.md).

| Command | Reply | Meaning |
| --- | --- | --- |
| `:RO#` | None | Request opening. |
| `:RC#` | None | Request closing. |
| `:RH#` | None | Stop and clear roof status. |
| `:R!#` | `1` | Invoke the roof safety override. |
| `:RS#` | `state,description#` | State is `c` closing, `o` opening, or `i` idle; description includes `CLOSED`, `OPEN`, or current status/error text. |
| `:RSL#` | Error text followed by `#`, or `No Error#` | Last recorded roof error. |

Open/close requests do not report whether movement started; use `:RS#` to
observe the result. The intended `:R+#` high-power command is currently
unavailable in this version.

## Dome

Requires configured dome axes; see [Dome setup](../setup/dome.md).

| Command | Reply | Meaning |
| --- | --- | --- |
| `:DC#` | None | Start finding home; requires a stopped dome with no home search pending. Allowed when unparked, or from Park failed if every enabled axis has a home switch. |
| `:DF#` | None | Reset the position reference to configured home; rejected while either axis is moving. |
| `:DH#` | None | Halt motion. |
| `:DP#` | `1` or `0` | Start parking; rejected during motion or a pending home search. |
| `:DQ#` | `1` or `0` | Save the current position as park; requires a stopped dome with no home search pending. |
| `:DR#` | `1` or `0` | Unpark from saved park; succeeds without action if already unparked. |
| `:DZ#` | Three decimal places followed by `#` | Current azimuth, degrees. |
| `:Dzangle#` | None | Set target azimuth, 0-360 degrees. |
| `:DA#` | Three decimal places followed by `#` | Current altitude; requires axis 2. |
| `:Daangle#` | None | Set target altitude, 0-90 degrees; requires axis 2. |
| `:DN#` | One character without `#` | Sync azimuth alone to its target; requires a stopped, unparked dome with no home search pending. |
| `:DS#` | One character without `#` | Start goto to the target azimuth and configured altitude; requires an unparked dome with no home search pending. |
| `:DU#` | `P#`, `K#`, `S#`, `H#`, or `I#` | Parked, parking, slewing, stopped at configured home, or idle. |

For `:DN#` and `:DS#`, replies are `0` success; `1` below horizon; `2` above
overhead; `3` standby; `4` parked; `5` goto active; `6` outside limits;
`7` hardware fault; `8` already moving; `9` unspecified slew error. Some other
failures can also return `0`, so check dome status and actual movement as well.

Enter angles as decimal numbers, such as `270.5`, without exponent notation.
Invalid or out-of-range angle inputs leave the previous target unchanged.
The target-setting commands still send no reply.

## AutoClose plugin

These commands require the AutoClose plugin and its commands enabled in your
firmware.

| Command | Reply | Meaning |
| --- | --- | --- |
| `:SO1#` | `ON#` | Enable the override that suppresses the plugin's automatic roof closing. |
| `:SO0#` | `OFF#` | Clear that override. |
| `:GO#` | `ON#` or `OFF#` | Read the override state. |

The override starts off after reboot. The plugin's closing logic applies when
`ROOF_AUTOCLOSE_SAFETY == OFF`. If standard roof auto-closing is enabled,
the plugin override does not disable it.

Mains-delay and wind-recovery timing match the normal safety status and do
not speed up with plugin polling. With no configured safety inputs, the
plugin treats conditions as unsafe. Its optional warning output updates
while the override is active: slow blinking for safe conditions, fast blinking
for unsafe conditions. `AUTOCLOSE_OUTPUT_PIN OFF` disables that output.

## Command availability

Use the commands listed here for OCS. The full OnStepX command set is not
available; for example, OCS has no `:GE#` error-query command. Check the roof
or dome status query for movement results and equipment errors.

## Optional checksummed requests

For checksummed requests, use `;payloadCCS#`. `CC` is the uppercase two-digit
hexadecimal sum of the payload bytes modulo 256, and `S` is a one-character
sequence identifier. For example, `;IN97A#` requests the firmware version.
The reply is `payloadCCS#`, with a checksum of the reply payload and the same
sequence identifier. These checksum fields also apply to otherwise boolean
or unframed replies.

[Documentation home](../README.md)
