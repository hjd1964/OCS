# Check motor speed and controller load

Begin with the scale, direction, current, and limits in [Dome setup](dome.md),
or [Servo setup](servo.md) for encoder-feedback drives. A platform's timer
resolution alone does not establish a usable dome speed.

## Choose an initial speed

Set `AXISn_SLEW_RATE_DESIRED` conservatively, in degrees per second. For a
stepper, multiply the desired angular speed by the active steps per degree to
estimate physical STEP demand; account for any different slew microstep mode.
Check the driver's pulse-width requirements and current settings using the
[driver wiring reference](../../src/lib/axis/motor/stepDir/WIRING.md).

For a servo, also check encoder throughput, output limits, and PWM resolution.
Follow [servo tuning](servo.md#tune-short-moves-and-holding) before increasing
speed or load.

## Verify under normal load

1. Check short moves in both directions and Stop at low speed.
2. Repeat with the normal mechanical load and full intended travel.
3. Keep normal network traffic, sensors, displays, and other configured tasks
   active during testing. Include both axes when fitted.
4. Increase speed gradually, watching for missed motion, incorrect angles,
   encoder/driver faults, and delayed responses.
5. Recheck home, travel limits, park, and restart behavior at the chosen speed.

Allow saved settings to finish committing before removing power. Flash writes
can pause execution even with hardware timers. See
[storage timing](../../src/lib/nv/README.md#delayed-commit-and-busy-gate).

## Check resources when timing is unreliable

OCS uses timer channels for its watchdog and relay timing as well as dome
motors. Other libraries can consume timers or PIO resources. Arduino-Pico
can use the optional PIO step/dir backend described in
[Dome setup](dome.md#rp2040--rp2350-pio-stepping).

Use [Platform limits](../reference/platform-limits.md) for timer capacity,
STEP timing, PIO behavior, and performance verification. Shared scheduler
allocation and diagnostics are in [OnTask backends](../../src/lib/tasks/BACKENDS.md).

[Documentation home](../README.md)
