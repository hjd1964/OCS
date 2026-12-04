# OCS
Observatory Control System

See http://www.stellarjourney.com/index.php?r=site/observatory_control for more information.

Be sure to review the <b>Config.h</b> file too since that's where most of the configuration is done!

Start with the [setup guides](docs/README.md) for controller configuration,
weather sensors, power, lighting, thermostat, roof/shutter, and dome control.
The [command reference](docs/reference/COMMAND_REFERENCE.md) covers serial/network control.

The first boot after upgrading from the previous storage format resets saved
settings to defaults:
thermostat setpoints and roof position timers are zero, remembered power outputs
are off, and the dome is unparked with zero park coordinates and backlash.
Re-enter the required settings after upgrading. Subsequent boots preserve saved
settings; `NV_WIPE ON` in `Extended.config.h` forces a reset on every boot until
disabled.
