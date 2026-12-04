# Dome Setup and Operation

Use this guide for azimuth rotation and an optional altitude axis. A
relay-operated shutter is configured separately in [Roof/shutter setup](ROOF_SETUP.md).

## Select the axes and drivers

In the **Dome Control Panel** section of [Config.h](../Config.h), set `DOME ON`
and choose `AXIS1_DRIVER_MODEL` for azimuth. Leave `AXIS2_DRIVER_MODEL OFF`
for an azimuth-only dome.

OCS supports standalone step/direction drivers, TMC2240 over SPI, and DC servo
drivers `SERVO_PE`/`SERVO_EE`. For a DC drive, follow
[Servo setup](SERVO_SETUP.md) before making normal dome moves.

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
[Platform notes](PLATFORM_NOTES.md) for capacity, pulse timing, and faults.
The native regression checks run with `python tests/stepDir/check_pio.py` on
Windows with MSVC and the Windows SDK installed.

## Stepper connections and current

Use [Stepper driver wiring](reference/STEPPER_DRIVER_WIRING.md) for STEP/DIR,
enable, standalone mode pins, SPI, and fault connections. Its
[implementation comparison](reference/STEPPER_DRIVER_WIRING.md#legacy-or-tmcstepper-implementation)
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
the [wiring reference](reference/STEPPER_DRIVER_WIRING.md#spi-wiring-and-tmc2240-exceptions).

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
[Servo setup](SERVO_SETUP.md#set-the-position-scale-and-output-limits).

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
[Sense input setup](SENSING_NOTES.md) for polarity and debounce examples.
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

## Save and use a park position

1. Establish a reliable physical position reference.
2. Move to the position where you want the dome to rest and wait for it to stop.
3. Choose Set Park to save that destination.
4. Choose Park and wait for a successful parked indication before powering down.
5. Keep the mechanism at that physical position while power is off. After a
   normal parked restart, use Unpark to resume operation.

Set Park only saves a destination. Command acceptance or stopped motors alone
do not prove that parking succeeded. After independent movement, a settings
reset, or a failed park, reestablish the physical reference before relying on it.

## Everyday operation and recovery

Unpark before moving. Enter a decimal azimuth from 0 to 360 degrees and, when
fitted, an altitude from 0 to 90 degrees. Choose Goto to move. Wait for a home
search or parking operation to finish, or use Stop to cancel it before starting
another operation.

Sync assigns the target azimuth to the present position without moving it.
Use it only when the dome is stopped and unparked and you know its true bearing.
It does not change the altitude reference.

| Indication or problem | What to check or do |
| --- | --- |
| **Failed initialization!** | Check assigned pins, enabled home/limit inputs, driver/encoder wiring, and startup diagnostics; correct the cause and restart. |
| **Home failed** | Check the switch state, search direction, search distance/time, limits, and motor faults. Resolve the cause before searching again. |
| **Park failed** | If every enabled axis has a home switch, run Home successfully. Otherwise place the stopped dome at physical home and choose Reset Home. Then save a new park position. |
| Movement is refused | Check parked state, shutter-open indication, limits, and whether another operation is still active. |
| The reported angle disagrees with the dome | Check scale and direction, then reestablish the physical reference. |

For advanced diagnostics, see [Homing refinement](reference/DOME_CONTROL.md#homing-refinement),
[Coordinated motion failures](reference/DOME_CONTROL.md#coordinated-motion-and-faults),
and [Park restoration](reference/DOME_CONTROL.md#park-restoration-and-backlash).
For command control, see
[Commands](reference/COMMAND_REFERENCE.md#dome).

[All setup guides](README.md)
