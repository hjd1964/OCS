# Saved Settings and Upgrades

Keep copies of [Config.h](../../Config.h) and
[Extended.config.h](../../Extended.config.h), and record any operating settings
you change on the website. Uploading firmware does not necessarily replace
saved settings with the defaults in those files.

## What is remembered

| Setting | What to expect after restart |
| --- | --- |
| Thermostat setpoints | Heating, cooling, and dehumidifying setpoints are restored. |
| Power devices | A device's state is restored when its memory option is enabled. A saved ON state can switch it on automatically. |
| Roof position estimate | Saved travel times help identify position; also check the physical end switches. |
| Dome | Park state, park coordinates, and backlash settings are retained. |
| Network | Previously saved connection settings may still apply after an upload. |

## Before and after an update

1. Stop movement and record the network settings, thermostat setpoints, power
   states, and any home/park settings you need to restore.
2. Save both configuration files before replacing or editing the firmware.
3. Follow [Controller setup](../setup/controller.md) to upload and reconnect.
   If its address changed, check the
   configured network defaults and the upgrade notes below.
4. Check sensor values and physical roof/dome position before enabling
   automatic operation. Restore any settings cleared by the update and complete
   the [startup checks](../operate/startup.md).

## Upgrading from the previous storage format

The first startup when upgrading from the previous storage format resets
saved settings:

- Thermostat setpoints become zero, disabling automatic climate outputs.
- Remembered power outputs start off.
- Roof travel estimates are cleared.
- The dome starts unparked, with zero park coordinates and backlash.
- Network settings start from the configured defaults.

Reconnect using those network settings and restore desired setpoints and power
states. A partly open roof needs its physical position and switches checked;
cleared travel estimates cannot identify it by themselves. Reestablish the
dome's physical reference and park settings. Subsequent restarts preserve
settings normally.

## Dome parking settings update

When upgrading from the earlier combined dome settings, park position, park
state, and backlash return to defaults. Other controller settings are unaffected
by this dome-only change. Reestablish the physical reference and save the
required park position before using Park; see [Dome operation](../operate/dome.md).

## Pico flash EEPROM

Arduino-Pico builds use 4 KB of internal flash-backed settings by default; no
external EEPROM is needed. Allow at least the default five-second save delay
before removing power after a change. Changing storage backends does not copy
settings between them. Detailed core and commit behavior is in the
[backend selection](../../src/lib/nv/README.md#backend-selection) and
[flash commit timing](../../src/lib/nv/README.md#delayed-commit-and-busy-gate).

## Deliberately reset settings

1. Record the settings you want to restore and stop equipment movement.
2. Set `NV_WIPE ON` in `Extended.config.h`, upload, and allow OCS to start.
3. Set `NV_WIPE OFF` and upload again.
4. Re-enter settings and check network access, outputs, sensors, and roof/dome
   reference before automatic operation.

Leaving `NV_WIPE ON` resets settings at every startup. If settings unexpectedly
disappear, check this option. A reported storage error needs its cause resolved
before you rely on settings being retained.

[Documentation home](../README.md)
