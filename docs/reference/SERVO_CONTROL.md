# DC Calibration, Feedback Loops, and Timing

Basic motor/encoder selection, scale, direction, wiring, and position PID tuning
belong in [Servo setup](../SERVO_SETUP.md). This page covers calibration modes,
optional feedback paths, and the timing budgets of the shared servo library.

## Position filters and encoder origin

`AXISn_SERVO_FLTR` supports `OFF`, `ROLLING`, and `KALMAN`. `ROLLING` uses
`AXISn_SERVO_FLTR_WSIZE`; `KALMAN` uses `AXISn_SERVO_FLTR_MEAS_U` and
`AXISn_SERVO_FLTR_VARIANCE`. Position smoothing does not smooth the velocity
feedback path; tune that path using the [estimator topic](SERVO_ESTIMATOR.md).

`AXISn_ENCODER_ORIGIN` supplies the configured encoder origin independently of
encoder reversal and scale. OnStepX's mount startup-authority and automatic
absolute-origin workflows are not exposed by OCS merely by defining their names.

## Calibrate one DC servo

To measure breakaway and minimum holding commands, add these options in
`Extended.config.h`, before library headers are included, then rebuild:

```cpp
#define CALIBRATE_SERVO_DC
#define CALIBRATE_SERVO_AXIS 1
```

`CALIBRATE_SERVO_AXIS` is one axis number from **1 to 9**, not a bitmask. It
defaults to axis 1 if omitted. The axis must be configured as a servo with a
real encoder; virtual encoders are skipped. The application must expose that
axis for it to be usable. For OCS, select dome axis **1 or 2**, with that axis
configured as `SERVO_PE` or `SERVO_EE`.

Enabling the selected servo starts its forward and reverse calibration tests.
Use `DEBUG VERBOSE` to see progress and the final per-axis report. Breakaway
tests start at 2.5% of the driver's velocity range and increase in 0.1% steps,
with a zero-command settling pause between attempts. Holding tests use a kick
followed by a lower command. The report gives `u_break`, `u_hold`, measured
counts and speeds for both directions; it does not save or apply these results.

Only the selected axis enters calibration. Other servos retain their normal
control path and acceleration settings. After completion or failure, the selected
axis holds zero output; position PID and motion feed-forward remain bypassed.
Disable and re-enable the selected axis to start a fresh calibration run.
Remove `CALIBRATE_SERVO_DC` and rebuild to return it to normal
operation. Replace the old `CALIBRATE_SERVO_AXIS_SELECT` bitmask with
`CALIBRATE_SERVO_AXIS`; the old option now produces a compilation error.

## Understand the two control loops

```text
Target position --> position PID --> velocity correction --+
Requested motion ----------------> velocity feed-forward --+--> velocity command
                                                               |
                        acceleration / deadband / reversal delay
                                                               |
                       DC velocity PI (optional) or duty mapping
                                                               |
                           PWM --> H-bridge --> motor --> encoder
                                                   |         |
                          position feedback <------+---------+
                          measured velocity <----------------+
```

The position PID compares the target count with encoder position and produces
a correction in encoder counts per second. The requested motion supplies
velocity feed-forward, so PID does not have to generate all the movement.
The DC driver then converts the combined velocity command into PWM duty.

With the optional inner velocity loop enabled, measured encoder speed also
corrects that duty. This is **feed-forward plus PI**, with proportional and
integral terms and no derivative term. `DUAL_PID` selects tracking/goto gains
for the outer position loop; it does not enable the inner velocity loop.

With the inner loop disabled, position feedback still operates. Only the
motor-side speed correction is removed; duty follows the configured mapping.
Neither mode measures motor current or implements a torque/current loop.

## Enable the optional DC velocity loop

Add these global options in `Extended.config.h`, before library headers are
included, then rebuild:

```cpp
#define ENCODER_VELOCITY ON
#define SERVO_DC_VPID ON
```

`ENCODER_VELOCITY` defaults to `OFF`. Unless explicitly specified,
`SERVO_DC_VPID` follows it: `ON` when encoder velocity support is enabled,
otherwise `OFF`. These options apply to all applicable DC servo axes.
To retain encoder velocity estimation while using duty mapping, explicitly
set `SERVO_DC_VPID OFF`.

Set the measurement window, period/count blend, and stop timeout using the
[encoder velocity estimator topic](SERVO_ESTIMATOR.md). It is the single source
for those settings, startup/fallback behavior, and low-speed calculations.

The inner-loop runtime parameters are:

| Parameter name | Default | Range / meaning |
| --- | --- | --- |
| `Vel Kp` | `0.2` | 0-10, proportional gain on normalized velocity error. |
| `Vel Ki` | `0.5` | 0-10, integral gain using elapsed seconds. |
| `Vel Imax` | `0.2` | 0-1, maximum absolute integral contribution before duty-range mapping. |

These are shared-library runtime axis parameters, separate from
`AXISn_PID_P/I/D`. OCS currently does not route OnStepX's `:GXA...#` and
`:SXA...#` parameter commands or expose these inner-loop gains in its dome
panel. Enabling the loop uses the defaults above; changing them requires
application access to the shared axis parameter API.

For an integration that exposes that API, enumerate parameter names and limits
instead of hard-coding indices: enabling the inner loop inserts three parameters
before the position gains. Reinitialize the affected saved axis settings when
changing this build option, then deliberately restore the tuning. See
[Saved settings](../NV_NOTES.md).

For interpretation, the inner controller normalizes commanded and measured
speed by the driver's maximum counts/second. It projects measured speed onto
the commanded direction, adds velocity feed-forward, proportional correction
and the bounded integral, then clips the result to 0-1. A nonzero result is
mapped between minimum and maximum duty; zero requests inactive outputs.
Integration is conditional at saturation. Zero commands and reversal handling
clear the integral; control gaps over 200 ms also discard old integral state.
That 200 ms threshold is recovery behavior, not an acceptable control period.

## Controller speed and timing

The current HAL settings request these axis/servo polling periods:

| Platform | Nominal poll rate | Period |
| --- | --- | --- |
| Teensy 4.0/4.1, STM32H7xx | 526.3 Hz | 1.9 ms |
| Teensy 3.6, STM32F407/F446 | 263.2 Hz | 3.8 ms |
| Teensy 3.5, STM32F303/F4x1 | 175.4 Hz | 5.7 ms |
| Teensy 3.2 | 131.6 Hz | 7.6 ms |
| ESP32 HALs, STM32F103 | 105.3 Hz | 9.5 ms |
| AVR, M0, ESP8266, RP2040/RP2350 HALs, generic default | 100 Hz | 10 ms |

These are scheduler targets from `src/HAL`, not measured worst-case intervals
or statements that every board has a suitable controller pinmap. CPU load,
interrupt latency and blocking operations affect actual timing. Slower boards
can suit slow mechanisms, but establish their encoder and control margins
under full load before choosing them for demanding speed regulation.

Three different rates must be kept separate:

1. **PWM carrier:** switches the power stage, usually much faster than control
   updates. Increasing it does not make the feedback loop run faster.
2. **Servo poll:** reads position/velocity and updates the DC inner loop. The
   inner loop runs in this cooperative task, not in a separate high-rate ISR.
3. **Position PID:** QuickPID defaults to `PID_SAMPLE_TIME_US 10000`. It
   computes on an eligible servo poll, so its actual rate can be below 100 Hz.
   A 1.9 ms poll with a 10 ms PID interval, for example, reaches the next
   eligible calculation after roughly 11.4 ms in an ideal regular schedule.

The motion-synthesis hardware timer advances requested position. Obtaining
that timer does not move encoder reading or either feedback calculation into
the timer ISR. The inner loop can update more often than the position PID on
a fast platform, but that separation is not automatic on slower platforms.
Tune the outer response slower than the established inner response. Change
`PID_SAMPLE_TIME_US` only with measured timing and retuning.

If the mechanism needs a faster feedback response than the measured polling
can deliver, use a dedicated drive/controller that closes the fast loops
locally, with an interface supported by the application. Increasing gains or
PWM frequency cannot make this cooperative control path meet a shorter deadline.

## Budget encoder throughput and PWM resolution

After [setting the position scale](../SERVO_SETUP.md#set-the-position-scale-and-output-limits),
calculate the peak input rate at the encoder shaft:

```text
counts/second = decoded counts/encoder revolution x encoder-shaft RPM / 60
```

A 1024-cycle full-quadrature encoder has 4096 decoded counts/revolution.
At 3000 RPM it produces 204800 counts/second, about 4.9 microseconds between
transitions. Both axes' interrupt work and all other firmware must fit that
budget. This is a required input rate, not a tested capability claim.

The shared `AB` implementation uses interrupts on both A and B pins. A fast
processor does not prevent lost counts during a long interrupt blackout.
PJRC explains this general constraint in its
[encoder latency guidance](https://www.pjrc.com/teensy/td_libs_Encoder.html);
OCS uses its own quadrature implementation, not that library's benchmarks.
Hardware quadrature peripherals help only when the selected firmware decoder
actually uses them. OCS currently does not wire `AB_ESP32` into its dome axes.

Use local encoder feedback for the most responsive loop. `SERIAL_BRIDGE` and
serial absolute encoders introduce acquisition and transport delay; budget
their actual update rate and transaction time, not just their position bits.
For long cables or high pulse rates, suitable receivers, clean edges and a
working count path matter as much as CPU clock speed. `PULSE_ONLY` infers
direction from the command and cannot independently detect back-driving;
`VIRTUAL` is for simulation, not physical feedback.

Choose PWM frequency from the bridge and motor requirements. Higher carrier
frequency can reduce available duty resolution and increase switching loss.
`SERVO_ANALOG_WRITE_FREQUENCY` and `SERVO_ANALOG_WRITE_RANGE` request the servo
PWM setup; range is `2^bits - 1`, for example 4095 for 12 bits. On shared
resolution hardware the servo range must match `ANALOG_WRITE_RANGE`; shared
frequency hardware also requires compatible frequency settings. Pins can
share a timer even when the API accepts a per-pin frequency. PJRC documents
the [PWM frequency/resolution tradeoff](https://www.pjrc.com/teensy/td_pulse.html).

## Shared implementation references

For the experimental OnStepX RA position filter, see
[Encoder learning filter](SERVO_LEARNING.md), including its intended loose-PID,
feed-forward operating case, frequency range and validation limits.

The control path is in [Axis.cpp](../../src/lib/axis/Axis.cpp),
[Servo.cpp](../../src/lib/axis/motor/servo/Servo.cpp),
[DcServoDriver.cpp](../../src/lib/axis/motor/servo/dc/DcServoDriver.cpp),
[DcServoDriver.h](../../src/lib/axis/motor/servo/dc/DcServoDriver.h), and
[EncoderBase.h](../../src/lib/encoder/EncoderBase.h).
Application selection is in [Dome.axis.cpp](../../src/observatory/dome/Dome.axis.cpp).

[Advanced topics](README.md) | [Setup guides](../README.md)
