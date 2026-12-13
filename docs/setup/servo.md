# Servo and DC Motor Setup

Use this guide for a dome driven by a DC motor with encoder feedback. This
is different from a hobby servo controlled by position pulses. Complete the
[Dome setup](dome.md) steps for limits and position reference, then use
[Dome operation](../operate/dome.md) for home and park.

## Choose the motor interface

| Driver setting | Required power stage |
| --- | --- |
| `SERVO_PE` | Direction plus PWM: PH1 supplies direction and PH2 supplies PWM. |
| `SERVO_EE` | Two PWM inputs: PH1 and PH2 drive opposite directions. |

Use a bridge rated for the motor's supply, continuous load, and starting/stall
current. Check its logic voltage, input truth table, current limiting, cooling,
and inactive/braking behavior. Controller pins supply control signals; they
do not supply motor current.

## Configure one axis first

For an azimuth drive with a quadrature encoder, start with:

```cpp
#define DOME ON
#define AXIS1_DRIVER_MODEL SERVO_PE
#define AXIS1_ENCODER AB
#define AXIS1_SERVO_FEEDBACK DUAL_PID
#define AXIS1_SERVO_FLTR OFF
```

Change `SERVO_PE` to `SERVO_EE` if required by the bridge. Here and below,
replace axis 1 with axis 2 when setting up the optional altitude drive.
Configure one axis and check it before adding the other.

Match `AXISn_SERVO_PH1_PIN`, `AXISn_SERVO_PH2_PIN`, encoder pins, and any
bridge enable/fault pins to the actual wiring. PE needs a hardware PWM output
on PH2; EE needs PWM on both outputs. Check `AXISn_SERVO_PH1_STATE` and
`AXISn_SERVO_PH2_STATE` against the bridge's inactive levels; both default to
`LOW`. Use native MCU pins for motor PWM and encoder signals.

For a serial encoder bridge, select `SERIAL_BRIDGE` and follow
[Serial connections](connections.md#connect-an-encoder-bridge). Match
`AXISn_ENCODER` to the fitted encoder: `AB`, `CW_CCW`, `PULSE_DIR`,
`PULSE_ONLY`, `AS37_H39B_B`, or `SERIAL_BRIDGE`. `VIRTUAL` is for simulation.
`PULSE_ONLY` infers direction and cannot independently detect back-driving.

## Set the position scale and output limits

Set `AXISn_STEPS_PER_DEGREE` to decoded encoder counts per degree of dome
movement. Include the complete drive reduction:

```text
counts per degree = decoded counts per encoder revolution
                  x encoder revolutions per dome revolution
                  / 360
```

For quadrature `AB`, check whether the encoder specification gives cycles or
already-decoded counts. Multiply cycles by four for full quadrature decoding;
do not multiply an already-decoded count twice.

Set a low initial `AXISn_SLEW_RATE_DESIRED`. Use
`AXISn_SERVO_DC_PWR_MIN` and `AXISn_SERVO_DC_PWR_MAX` to choose the PWM duty
limits for your installation. Defaults are 0% and 100%; these are duty
percentages, not measured motor current or watts. A large minimum can make
small corrections start abruptly.

Keep encoder wiring away from motor wiring. Match signal levels to the
controller and use suitable receivers for the encoder. Keep a physical means
of removing drive power available during the first tests.

## Verify feedback and direction

1. Build and upload with the initial settings. Check that the dome initializes
   without a motor or encoder error.
2. Use limited drive power and a short, low-speed move. Confirm that encoder
   feedback agrees with physical movement and that the angle scale is correct.
3. Check Stop and a move in the opposite direction. Remove drive power if the
   axis runs away or moves unexpectedly.
4. Correct scale and direction before increasing gains or speed.

`AXISn_REVERSE` changes axis drive direction. `AXISn_ENCODER_REVERSE` in
`Extended.config.h` corrects the encoder's sign. Treat them as separate
checks; increasing PID gains cannot correct a direction mismatch.

## Tune short moves and holding

Start with position filtering `OFF`, modest P, small I, and little or no D.
Change one gain at a time using `AXISn_PID_P`, `AXISn_PID_I`, and
`AXISn_PID_D`, then rebuild and upload.

| What you observe | Adjustment to try after checking wiring and scale |
| --- | --- |
| Weak response or excessive lag | Increase P cautiously, within the available power. |
| Repeated hunting or oscillation | Reduce P; check excessive I and filtering delay. |
| A persistent offset after settling | Add a small amount of I. |
| Overshoot followed by ringing | Reduce P or add a small amount of D; watch encoder noise. |

`DUAL_PID` lets you tune goto separately with `AXISn_PID_P_GOTO`,
`AXISn_PID_I_GOTO`, and `AXISn_PID_D_GOTO`. These default to the normal values.
Check both travel and settled holding. `PID` uses one set of gains throughout.
The supplied defaults are starting points, not a tune for every mechanism.

## Check the complete installation

Before normal use, verify short and long moves, low speed, reversals, clean
stops, stable holding, and home/limit operation. Repeat with the expected load,
both axes if fitted, and normal network and sensor activity. Stop and resolve
motor faults or unstable motion before continuing.

Continue with [Dome setup](dome.md#limits-and-position-reference) to
establish the physical reference, then
[save a park position](../operate/dome.md#save-and-use-a-park-position).

## Advanced tuning

Continue with the advanced topic you need:

- [Automatic breakaway and holding calibration](../../src/lib/axis/motor/servo/CONFIGURATION.md#calibrate-one-dc-servo).
- [Position filters and encoder origin](../../src/lib/axis/motor/servo/CONFIGURATION.md#position-filters-and-encoder-origin).
- [Optional inner velocity PI loop](../../src/lib/axis/motor/servo/CONFIGURATION.md#enable-the-optional-dc-velocity-loop), including runtime tuning limitations.
- [Encoder velocity estimation](../../src/lib/encoder/VELOCITY.md).
- [Control-loop timing](../../src/lib/axis/motor/servo/CONFIGURATION.md#controller-speed-and-timing) and [encoder/PWM budgets](../../src/lib/axis/motor/servo/CONFIGURATION.md#budget-encoder-throughput-and-pwm-resolution).

[Documentation home](../README.md)
