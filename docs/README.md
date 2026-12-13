# Use and set up OCS

OCS controls observatory power, lighting, weather monitoring, climate equipment,
and a roof, shutter, or dome. Use its website or a configured computer client.

## Use an installed controller

1. [Connect and check the observatory](operate/startup.md).
2. [Open, stop, and close a roof or shutter](operate/roof.md).
3. If fitted, [move, home, and park the dome](operate/dome.md).
4. Confirm closure and the required power states before leaving the observatory.

For a problem, go directly to [Troubleshooting](maintain/troubleshoot.md).
An already configured controller does not need a firmware upload to begin use.

## Build, install, or update a controller

1. [Identify the controller and its connections](hardware/README.md).
2. [Configure and upload OCS](setup/controller.md), or
   [back up an existing installation before updating](maintain/settings.md).
3. Configure each fitted device using the guides below. Channel numbers in
   examples are illustrative; use your board's actual assignments.
4. Test manual controls, input indications, interlocks, and Stop before enabling
   automatic closing or other unattended actions.
5. Restart the controller and check the settings you expect it to remember.

## Set up your equipment

| What you want to do | Guide |
| --- | --- |
| Display mains, supply, and battery readings | [Status monitoring](setup/status.md) |
| Switch equipment power | [Power devices](setup/power.md) |
| Control room lights or an LED strip | [Lighting](setup/lighting.md) |
| Read weather sensors and choose safe observing conditions | [Weather sensors](setup/weather.md) |
| Control heating, cooling, or a dehumidifier | [Thermostat](setup/thermostat.md) |
| Configure a roof or relay-driven shutter | [Roof and shutter setup](setup/roof.md) |
| Configure dome motors, scale, and limits | [Dome setup](setup/dome.md) |
| Set up a DC motor with encoder feedback | [Servo and DC motors](setup/servo.md) |

## Connections, calibration, and maintenance

| Task | Guide |
| --- | --- |
| Connect a computer, mount, GPS, or encoder bridge | [Connections](setup/connections.md) |
| Connect and check a switch or interlock | [Sense inputs](setup/inputs.md) |
| Calibrate voltage, current, or analog sensor readings | [Analog measurements](setup/analog.md) |
| Choose and check a reliable movement speed | [Motor timing and load checks](setup/platform.md) |
| Install a W5500-EVB-Pico controller | [Board guide](hardware/w5500-evb-pico/README.md) |
| Check standalone or SPI motor-driver connections | [Stepper driver wiring](../src/lib/axis/motor/stepDir/WIRING.md) |
| Back up, upgrade, or reset the controller | [Saved settings](maintain/settings.md) |

Settings shown in the setup guides are in [Config.h](../Config.h) unless stated
otherwise. Additional options are in [Extended.config.h](../Extended.config.h).
Rebuild and upload after editing either file.

## Find a technical detail

[Application and command reference](reference/README.md) covers OCS behavior,
integration details, and protocol tables. [Library documentation](../src/lib/README.md)
covers shared drivers, algorithms, timing, and storage internals. Library code
shared with OnStepX can provide features that OCS does not expose.
