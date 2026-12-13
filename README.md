# OCS Observatory Control System

See http://www.stellarjourney.com/index.php?r=site/observatory_control for more information.

OCS controls observatory power, lighting, weather monitoring, heating/cooling,
and roof, shutter, and dome equipment through a website or configured client.

Start with the [Documentation](docs/README.md) to use an installed controller,
set up equipment, update firmware, or diagnose a problem.

- [Connect and check an installed controller](docs/operate/startup.md)
- [Controller hardware and board guides](docs/hardware/README.md)
- [Configure and upload firmware](docs/setup/controller.md)
- [Back up, update, and restore settings](docs/maintain/settings.md)
- [Application and command reference](docs/reference/README.md)
- [Shared library documentation](src/lib/README.md)

Most installation settings are in [Config.h](Config.h); additional options
are in [Extended.config.h](Extended.config.h).

The first boot after upgrading from the previous storage format resets saved
settings to defaults:
thermostat setpoints and roof position timers are zero, remembered power outputs
are off, and the dome is unparked with zero park coordinates and backlash.
Re-enter the required settings after upgrading. Subsequent boots preserve saved
settings; `NV_WIPE ON` in `Extended.config.h` forces a reset on every boot until
disabled. Follow the [upgrade and restore procedure](docs/maintain/settings.md)
before returning to automatic operation.
