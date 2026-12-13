# Troubleshoot OCS

Stop unexpected movement and compare the controller's indications with the
physical equipment before retrying. Use the matching checks below to identify
the cause.

## Connection, clock, and configuration

| Symptom | Check first | Continue with |
| --- | --- | --- |
| Firmware will not build | Selected board, required libraries, and the first configuration error. | [Controller installation](../setup/controller.md) |
| Website is unreachable | Network connection, IP address, and saved network settings from before the upload. | [Network setup](../setup/controller.md#connect-to-your-network) |
| A panel is missing | Its `ON` setting and equipment assignments in `Config.h`. | [Enable panels](../setup/controller.md#enable-the-panels-you-will-use) |
| Clock is wrong or unset | Time source, timezone/display selection, network/GPS connection, and RTC battery. | [Time setup](../setup/controller.md#time-and-communications) |
| No command reply or unrelated text | Port, baud, command framing, RX/TX wiring, and another role/debug output sharing the port. | [Connection checks](../setup/connections.md#if-communication-fails) |
| Settings disappear after restart | `NV_WIPE`, the update's storage-format changes, storage errors, and time allowed for saves. | [Saved settings](settings.md) |

## Readings and outputs

| Symptom | Check first | Continue with |
| --- | --- | --- |
| A channel controls the wrong equipment | Pinmap, connector/channel number, and another feature using the same output. | [Board connections](../hardware/README.md) |
| Voltage or current is unavailable or implausible | Channel assignment, wiring, and conversion formulas; `x*NAN` is a placeholder. | [Analog calibration](../setup/analog.md) |
| Weather readings are missing or unsafe | Sensor power, connection, valid samples, and configured thresholds. | [Weather setup](../setup/weather.md) |
| Mains status is incorrect or delayed | Input polarity, monitor wiring, and configured mains-safety delay. | [Mains monitoring](../setup/status.md#mains-loss-and-safety-status) |
| A switch indication is wrong | Active level, pullups, debounce, and actual input voltage. | [Sense input checks](../setup/inputs.md) |
| Power returns on after restart | The device's saved state and memory option. | [Power setup](../setup/power.md) |
| Climate outputs do not behave as expected | Sensors, relay assignments, and active setpoints, including zeroed values after an upgrade. | [Thermostat setup](../setup/thermostat.md) |

## Roof or shutter

| Symptom | Check first |
| --- | --- |
| Unknown position | Physical position, end switches, and saved travel estimate. A longer timeout does not establish position. |
| Both limits ON | Switch wiring and active-level settings. |
| Early or late travel error | Actual travel time, starting-switch release, and end-switch operation. |
| Close waits for the mount | Mount connection/relay, park confirmation, interlock, and timeout. Stop cancels the pending close. |
| Open is refused while unsafe | Weather/mains readings and configured thresholds. Safety auto-close can prevent opening. |

Use [Roof setup](../setup/roof.md) for wiring and travel tests, and
[Roof operation](../operate/roof.md) for normal controls. Detailed Stop,
park-handshake, and override behavior is in the [Roof reference](../reference/roof-control.md).

## Dome

| Indication or symptom | Check first |
| --- | --- |
| **Failed initialization!** | Assigned pins, enabled home/limit inputs, driver/encoder wiring, and startup diagnostics. Correct the cause and restart; Reset Home does not clear initialization failures. |
| **Home failed** | Switch state, search direction, search distance/time, limits, and motor faults. Resolve the cause before another search. |
| **Park failed** | Reestablish the physical reference using the [dome recovery procedure](../operate/dome.md#everyday-operation-and-recovery), then save a new park position. |
| Movement is refused | Parked state, shutter-open indication, limits, and another active operation. |
| Reported angle disagrees with the dome | Scale, direction, and physical reference. |
| Motor faults or unreliable high-speed movement | Driver/encoder wiring, current/output limits, load, and timing resources. |

Use [Dome setup](../setup/dome.md), [Servo setup](../setup/servo.md), and
[Speed and load checks](../setup/platform.md). The
[Dome reference](../reference/dome-control.md) explains coordinated failures,
homing refinement, and park restoration.

[Documentation home](../README.md)
