# Advanced Controller Options

For board selection, network credentials, clock setup, and first connection,
use [Controller setup](../setup/controller.md). This page covers shared hardware
resources, recovery policies, and software-client behavior.

## Shared PWM settings

On ESP32 3.x, PWM outputs share `ANALOG_WRITE_RANGE` (default `255`, 8-bit)
and `ANALOG_WRITE_FREQUENCY` (default `1000` Hz). Set these in
`Extended.config.h` when required. Servo PWM settings must match the shared
range and frequency; a single pin cannot request independent settings.
For the servo timing budget, see [Control-loop timing](../../src/lib/axis/motor/servo/CONFIGURATION.md#controller-speed-and-timing).

## Ethernet connection recovery

The Ethernet manager can start before a cable or DHCP address is available.
It retries DHCP, performs DHCP maintenance, and starts the configured HTTP
and command listeners once an address is available. Connection checks wait
for an initial address before counting failures.

`CONNECT_CHECK_HOURS`, `CONNECT_CHECK_IP`, and `CONNECT_FAIL_WATCHDOG` control
optional checks and recovery. `WATCHDOG ON` requests a restart if the
controller stops responding.

## Clock validation and acquisition

| Source | Validation and retry behavior |
| --- | --- |
| NTP | Refreshes daily after success; retries every five minutes after an invalid reply. Invalid replies leave the clock unchanged. |
| DS3231 / DS3234 | Invalid saved time leaves the clock unset and reports a time-source error. Setting valid UTC clears the RTC's invalid-time flag. |
| SD3031 | Invalid calendar dates leave the clock unset; supported years end at 2099. The error clears when the RTC returns valid time. |
| Teensy internal RTC | Saved dates before 2022 are rejected, including the Teensy 4 core's January 1, 2019 default after RTC power loss. |

For setting the clock and recovering from a battery failure, follow the
[setup guide](../setup/controller.md#time-and-communications).

GPS synchronization requires valid date, time, and position samples less than
five seconds old. `GPS_MIN_WAIT_MINUTES` adds stabilization after a valid fix
(default two minutes). After synchronization, GPS acquisition repeats every
24 hours with the same stabilization wait.

`GPS_TIMEOUT_MINUTES` defaults to ten minutes; `0` waits indefinitely. A missing
serial stream fails the initial receiver check. A failed/timed-out acquisition
leaves the running clock unchanged and retries after 24 hours; restarting OCS
starts acquisition again. Keep the GPS port reserved between acquisitions.

If optional PPS disappears during a GPS or DS3231 read, OCS waits at most one
second before using ordinary GPS/RTC timing.

## Alpaca client behavior

HTTP GET reads status and HTTP PUT issues commands or changes settings.
Unsupported methods return HTTP 400 without performing the operation.

Each Alpaca device has eight connected-client slots. Repeated connect or
disconnect requests from one `ClientID` do not affect other clients. Requests
without `ClientID` share ID 0. Once all slots are occupied, another client
receives an error until a client disconnects or OCS restarts.

Device UUIDs and their update procedure belong in
[Controller setup](../setup/controller.md#enable-the-panels-you-will-use).

## Operation without the website

Setting all panel switches (`STAT`, `POWER`, `LIGHT`, `WEATHER`, `THERMOSTAT`,
`ROOF`, and `DOME`) to `OFF` removes their website panels. Equipment configured
through relay, sensor, and axis assignments can still operate and accept
commands. Alpaca remains available when `ASCOM_ALPACA_SERVER` is enabled.

[Documentation home](../README.md)
