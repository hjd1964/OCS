# Application reference

Use the [task guides](../README.md) to install, operate, or repair a controller.
These references explain OCS behavior when a procedure needs more detail.

| Detail to look up | Reference |
| --- | --- |
| Shared PWM settings, clock acquisition, Ethernet recovery, and Alpaca clients | [Controller services](controller-services.md) |
| Roof PWM, Stop sequencing, mount parking, and overrides | [Roof control](roof-control.md) |
| Dome homing refinement, coordinated failures, and park restoration | [Dome control](dome-control.md) |
| Input filtering, interrupt reads, registration, and roof/dome integration | [Input/output integration](input-output.md) |
| Serial port ownership, custom mappings, and transport latency | [Connections](transports.md) |
| Weather data age, thermostat precision, and Alpaca switch numbering | [Equipment APIs and persistence](equipment-api.md) |
| Platform timer reservations, motor timing, and PIO limits | [Platform limits](platform-limits.md) |
| Command frames, replies, checksums, and subsystem tables | [Command protocol](commands.md) |

For STEP/DIR, mode pins, SPI, and fault connections, use the
[technical driver wiring guide](../../src/lib/axis/motor/stepDir/WIRING.md).
For backup, upgrades, and resets, use [Settings maintenance](../maintain/settings.md).

Shared servo calibration, encoder estimation, scheduler backends, analog APIs,
and storage internals are maintained beside their implementations in the
[Library index](../../src/lib/README.md). Link to the owning document rather
than maintaining another copy of its technical explanation. Describe the
features OCS exposes; shared OnStepX code alone does not add an OCS feature.

[Documentation home](../README.md)
