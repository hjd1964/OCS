# Dome Setup

Use this guide for azimuth rotation and an optional altitude axis. A
relay-operated shutter is configured separately in [Roof/shutter setup](roof.md).

## Select the axes and drivers

In the **Dome Control Panel** section of [Config.h](../../Config.h), set `DOME ON`
and choose `AXIS1_DRIVER_MODEL` for azimuth. Leave `AXIS2_DRIVER_MODEL OFF`
for an azimuth-only dome.

OCS supports standalone step/direction drivers, TMC2240 over SPI, and DC servo
drivers `SERVO_PE`/`SERVO_EE`. For a DC drive, follow
[Servo setup](servo.md) before making normal dome moves.

| Setting | What to enter for each fitted axis |
| --- | --- |
| `AXISn_DRIVER_MODEL` | The supported driver connected to the axis. |
| `AXISn_DRIVER_MICROSTEPS` | For a stepper, the microstep setting fitted/configured on the driver. |
| `AXISn_DRIVER_STATUS` | The fault/status monitoring available on that driver. |
| `AXISn_STEPS_PER_DEGREE` | The complete drive's position scale, calculated below. |
| `AXISn_REVERSE` | The direction setting confirmed by a short test move. |
| `AXISn_SLEW_RATE_DESIRED` | A low initial speed, in degrees per second. |
| `AXISn_POWER_DOWN` | Whether to release power when idle; allow for mechanisms that need holding torque. |

Here `n` is 1 or 2. Check the actual driver, encoder, and switch pin assignments
against the controller wiring before uploading.

## RP2040 / RP2350 PIO stepping

With the Arduino-Pico core, add `#define STEP_DIR_PIO ON` to `Config.h` to
select `StepDirPioMotor` for both configured step/dir dome axes. The default
is OFF, keeping the existing timer motor. `STEP_WAVE_FORM SQUARE` (default)
and `PULSE` are supported. Mixed step/dir and servo configurations keep the
servo backend for the servo axis. This does not enable additional driver models
or more than the two dome axes; existing OCS driver choices still apply.

STEP must be a native GPIO below 32. PIO uses two state machines per motor
and does not consume the watchdog or relay hardware-timer channels. Other
libraries can reduce the available PIO resources. See
[Platform notes](../reference/platform-limits.md) for capacity, pulse timing, and faults.
The native regression checks run with `python tests/stepDir/check_pio.py` on
Windows with MSVC and the Windows SDK installed.

## Stepper connections and current

Use [Stepper driver wiring](../../src/lib/axis/motor/stepDir/WIRING.md) for STEP/DIR,
enable, standalone mode pins, SPI, and fault connections. Its
[native implementation notes](../../src/lib/axis/motor/stepDir/WIRING.md#native-tmc-implementation)
also explains which shared-library driver choices OCS exposes. Set a standalone
driver's current using its module controls.

For TMC2240, configure run, hold, and goto current in peak mA using
`AXISn_DRIVER_IRUN`, `AXISn_DRIVER_IHOLD`, and `AXISn_DRIVER_IGOTO`.
Convert RMS to peak by multiplying by approximately 1.414 when required.
OFF selects 300 mA run, half run current for hold, and run current for goto.
Run/goto must be positive and hold must not exceed run. Match the motor,
module, supply, and cooling limits before increasing current or speed.

Select TMC2240 microsteps as a power of two from 1 to 256 and use that value
in the scale calculation below. SPI readback and IREF requirements are in
the [wiring reference](../../src/lib/axis/motor/stepDir/WIRING.md#spi-wiring-and-tmc2240-current-reference).

## Set the position scale

For a stepper:

```text
steps per degree = full steps per motor revolution
                 x microsteps
                 x motor revolutions per dome revolution
                 / 360
```

A 200-step motor at 16 microsteps with 180 motor revolutions per dome revolution
gives 1600 steps per degree. Include every gear, belt, and wheel ratio.
For a DC servo, use decoded encoder counts per degree instead; see
[Servo setup](servo.md#set-the-position-scale-and-output-limits).

After uploading, compare a short move with the physical angle traveled. Correct
the scale before making larger moves.

## Limits and position reference

Set `AXIS1_LIMIT_MIN` and `AXIS1_LIMIT_MAX` to match the available azimuth travel
and cable range. Signed coordinates allow travel on different sides of zero.
Use `AXIS1_WRAP ON` only for a mechanism and cabling that permit continuous
rotation; it ignores the azimuth travel limits and chooses the nearest
angular target. Set `AXIS2_LIMIT_MIN`/`AXIS2_LIMIT_MAX` for a fitted altitude axis.

Configure home and limit switch pins and their active levels.
`AXISn_SENSE_HOME`, `AXISn_SENSE_LIMIT_MIN`, and `AXISn_SENSE_LIMIT_MAX` take
`HIGH`/`LOW` trigger settings, not numbered Sense channels. See
[Sense input setup](inputs.md) for polarity and debounce examples.
Verify each switch both active and inactive before a search.

Choose the reference procedure that matches your installation:

| Situation | What to do |
| --- | --- |
| Home switches are fitted | Stop and unpark the dome, then request Home. Allow its search and slower refinement passes to finish successfully. |
| No home switch is fitted | Place the stopped mechanism at its configured physical home position and choose Reset Home. |
| You are returning to home without switches | Home moves using the existing position reference; it cannot recover a lost reference. |

Reset Home assigns the configured home coordinates to the present physical
position. It does not first move the dome there. Home and Reset Home require
stopped axes.

## Check movement and the shutter lock

1. Make a short, low-speed move and confirm the direction and angle.
2. Check Stop, both movement directions, home switches, and travel limits.
3. If `DOME_SHUTTER_LOCK ON`, open the shutter fully and verify its open
   indication before Goto, Home, Park, or Unpark. This option requires the
   roof/shutter controller to be configured.
4. Repeat with the normal load before increasing speed.

If the dome reports **Failed initialization!**, correct the configuration or
hardware fault and restart. Reset Home does not clear initialization failures.

## Continue with normal operation

After movement, limits, and shutter-lock checks pass, follow
[Dome operation](../operate/dome.md) to move, sync, establish a reference,
save a park position, and recover from home or park failures.

[Documentation home](../README.md)
