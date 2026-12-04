# OCS Setup Guides

Start with [Controller setup](GETTING_STARTED.md), then follow the guides for
the equipment fitted to your observatory. Each guide covers what to connect,
which settings to change, how to check the result, and what to do if it fails.

## First installation

1. Select your board, configure the network and clock, then upload OCS using
   [Controller setup](GETTING_STARTED.md).
2. Configure and check each device below. Use your board's actual channel
   assignments; the numbers in examples are illustrative.
3. Test manual controls, input indications, and Stop before enabling automatic
   roof closing or other unattended actions.
4. Restart the controller and check the settings you expect it to remember.
   See [Saved settings and upgrades](NV_NOTES.md).

## Set up your equipment

| What you want to do | Guide |
| --- | --- |
| Display mains, supply, and battery readings | [Status monitoring](STATUS_SETUP.md) |
| Switch equipment power | [Power devices](POWER_SETUP.md) |
| Control room lights or an LED strip | [Lighting](LIGHTING_SETUP.md) |
| Read weather sensors and choose safe observing conditions | [Weather sensors](WEATHER_SETUP.md) |
| Control heating, cooling, or a dehumidifier | [Thermostat](THERMOSTAT_SETUP.md) |
| Operate a roof or relay-driven shutter | [Roof and shutter](ROOF_SETUP.md) |
| Rotate and position a dome | [Dome](DOME_SETUP.md) |
| Set up a DC motor with encoder feedback | [Servo and DC motors](SERVO_SETUP.md) |

## Connections and calibration

| Task | Guide |
| --- | --- |
| Connect and check a switch or interlock | [Sense inputs](SENSING_NOTES.md) |
| Connect a computer, mount, GPS, or encoder bridge | [Serial connections](SERIAL_NOTES.md) |
| Calibrate a voltage, current, or analog sensor reading | [Analog measurements](ANALOG_NOTES.md) |
| Compare platform timers, resolution, and PIO motor support | [Platform notes](PLATFORM_NOTES.md) |
| Install a W5500-EVB-Pico controller | [W5500-EVB-Pico setup](W5500_EVB_PICO.md) |
| Check standalone or SPI motor-driver connections | [Stepper driver wiring reference](reference/STEPPER_DRIVER_WIRING.md) |
| Back up, upgrade, or reset the controller | [Saved settings](NV_NOTES.md) |

Settings shown in the guides are in [Config.h](../Config.h) unless stated
otherwise. Additional options are in [Extended.config.h](../Extended.config.h).
Rebuild and upload after editing either file.

## Advanced topics

The setup guides link directly to advanced options where they apply, including
roof PWM, custom serial ports, servo calibration, and motion diagnostics.
Browse the [advanced topics index](reference/README.md) for those topics,
integration details, and command tables.
