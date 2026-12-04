# Setting Up Encoder Velocity Estimation

Use this with [Servo and DC motor setup](../SERVO_SETUP.md). The estimator belongs
to the shared `/lib`; these settings and calculations also apply to OnStepX.
Start with verified position counts and direction, then tune the estimator
before increasing the inner velocity PI gains.

## Establish the measurement scale

Compute the expected decoded counts per second at the **lowest required
continuous speed**, and again at maximum slew:

```text
count rate = decoded counts per degree x degrees per second
count spacing in seconds = 1 / absolute count rate
expected counts per window = absolute count rate x window_us / 1000000
```

For an equatorial RA axis tracking at approximately one revolution per
sidereal day, use about 0.004178 degrees/second. For example, 24000 decoded
counts/degree gives about 100 counts/second at tracking and roughly 10 ms
between counts. Use your actual axis rate for other axes and operating modes.
At 2400 counts/degree the same motion produces about 10 counts/second and
100 ms between counts. These are calculated examples, not encoder ratings.

The [servo setup guide](../SERVO_SETUP.md#set-the-position-scale-and-output-limits)
covers position-scale calibration and quadrature count conventions.

## Identify where the timing comes from

| Encoder path | Estimator information | Main limitation |
| --- | --- | --- |
| `AB`, `CW_CCW`, `PULSE_DIR`, `PULSE_ONLY` | Interrupt timestamps for accepted transitions, direction, accumulated count. | Edge noise and interrupt latency; PULSE_ONLY direction is inferred. |
| Sampled paths such as `AB_ESP32`, BiSS-C, `KTECH_IME`, `SERIAL_BRIDGE` | Count changes and elapsed time between reads that report movement. | Read cadence, quantization and transport delay; no timestamp for each physical edge. |
| A path without timing updates | Count-window estimate; the servo can use raw position differences when the estimate is unavailable. | Verify the selected implementation rather than assuming it supplies edge timing. |

Selection depends on the application: OCS dome supports only the encoder
choices in its configuration validation; OnStepX wires additional choices,
including `AB_ESP32`, into its mount axes.

An edge-period estimate needs successive transitions in the same direction
before it has a usable period. On reversal, the first opposite-direction edge
clears that period; the second edge in the new direction establishes a new one.
This avoids interpreting a quick recrossing of the same boundary as a very high
speed. Completed count windows supply the estimate while the period is unavailable;
a window straddling a reversal can still contain motion from both directions.
A sampled encoder first needs a baseline read and a later count change.
After an observed stop, its first new count starts fresh period timing; the
next count change establishes the period. The count-window path remains
available during this transition. Idle time is excluded from the restarted
period estimate, even when the microsecond clock wraps during the stop.
At startup `NaN` can mean "not enough information yet"; it does not by itself
mean an encoder fault. Once initialized, a zero estimate is used as zero speed;
it does not invoke the servo's `NaN` fallback.
The fallback uses raw position changes between timed servo polls. Its baseline
stays current while native velocity is available, so switching to the fallback
does not include old motion. A first or same-timestamp sample reports zero;
same-timestamp count changes are included in the next timed interval.

**Sampled encoders need particular care at low speed.** Zero-count reads retain
the timing baseline until the count changes. A count every 100 ms therefore
gives a 10 counts/second period estimate even when polling every 1 or 10 ms;
it no longer treats the final poll interval as the entire count period.

The timestamps still mark detected count changes, not physical transitions.
Read jitter, transport delays and batched count updates limit accuracy. Compare
the estimate with count change over a longer known interval. The count-window
term can still pulse when its window contains only an occasional count; choose
the blend and window accordingly. If obtaining several counts requires hundreds
of milliseconds, more encoder resolution or true edge timing is usually needed
for responsive inner-loop control.

## Start with explicit settings

Enable the [optional velocity path](SERVO_CONTROL.md#enable-the-optional-dc-velocity-loop)
first. Set the estimator-specific options in Extended.config.h:

```cpp
#define ENCODER_VEL_WINDOW_US 10000UL
#define ENCODER_VEL_STOP_US 300000UL
#define ENCODER_VEL_BLEND_COUNTS 4.0F
```

These are global compile-time settings; rebuild to change them. Keep the
window and blend count strictly positive and use a positive stop timeout.
They are not runtime axis parameters. Reinitialize saved axis parameters when
first changing `SERVO_DC_VPID`, since it changes the parameter layout.

If an integration exposes the shared inner-loop parameters, set `Vel Kp` and `Vel Ki` to zero for initial measurement checks.
This retains the estimator and the same parameter layout while the driver
uses feed-forward duty mapping. The outer position controller remains active;
keep it conservatively tuned and limit the initial speed and duty.

## Set the window first

Start at 10 ms. The count estimate is count change divided by **actual elapsed
time** when a read reaches the window threshold. It is not an independent
10 ms interrupt, and a 10 ms request on a 9.5 ms poll can update after 19 ms.
Between updates the established estimate is held, subject to the stop timeout.

Longer windows reduce count quantization but add feedback delay. Try 20 ms
when counts are noisy and the mechanism can tolerate the delay. For sampled
encoders, calculate whether even this window contains enough counts at the
lowest speed. For edge-timed encoders, a sparse count window can instead be
supported by a reliable period estimate.

Do not increase position-filter smoothing to repair noisy velocity: the
velocity path uses raw encoder information before the position filter.
`ENCODER_FILTER` is a separate transition/noise rejection setting; excessive
filtering can reject legitimate high-speed transitions and change the apparent
speed. Check it against the shortest valid pulse spacing at maximum slew.

## Set the blend for the selected encoder

When a valid period estimate exists, the blend at a window update is:

```text
a = clamp(abs(count change) / ENCODER_VEL_BLEND_COUNTS, 0, 1)
velocity = a x count-window velocity + (1 - a) x period velocity
```

If the period is unavailable, the count-window estimate is used directly.
With the default blend count of 4, a one-count window gives 25% count weight,
two counts 50%, and four or more counts 100%. With a true 10 ms window, full
count weighting starts at about 400 counts/second; actual elapsed windows can
shift that point. The blend number is a count threshold, not a percentage,
sample count, or smoothing time constant.

For clean edge timing at slow tracking speed, increasing the blend count to
8 can favor the period estimate longer. If period timing is jittery, or a
sampled encoder delivers irregular batches of counts, increasing
this number can make the result worse. Use enough counts per window and a
lower threshold to favor the count estimate in that case, then verify at the
slowest speed. Do not assume one blend value suits every encoder type.

## Set the stop timeout from the slowest count spacing

The timeout must exceed legitimate gaps between transitions/count updates,
including jitter. As an initial engineering choice for reliable edge timing,
allow a few expected count spacings, then verify actual behavior. At 10
counts/second the nominal gap is 100 ms, so the default 300 ms allows about
three gaps. At 1 count/second the default times out before the next count;
simply increasing PI gains will not fix that.

A longer timeout also holds the last measured motion longer after the shaft
actually stops. Test both slow continuous movement and a real stop. Choose
the shortest timeout that gives stable slow-speed feedback with adequate
margin. If the required timeout is too long for the mechanism to respond
properly, improve the measurement resolution instead of concealing the delay.

There is a hardware-dependent limit: initialization converts the timeout to
`HAL_FAST_TICKS` and caps it at `0x7FFFFFFF` ticks. The maximum represented
timeout is therefore approximately:

```text
maximum seconds = 2147483647 / HAL_TICKS_PER_SECOND()
```

For a 600 MHz cycle-counter clock this is about 3.58 seconds; for a 240 MHz
clock, 8.95 seconds; with a 1 MHz microsecond clock, about 2147 seconds.
Check the selected path in `src/HAL/HAL_FAST_TICKS.h`; CPU speed alone does
not prove which tick source is active. An oversized `ENCODER_VEL_STOP_US`
does not extend beyond this cap. The 32-bit tick source also wraps, so do not
expect edge timing to resolve arbitrarily long pulse gaps. Keep timing tests
within the clock's useful range and include long stationary periods.

Sampled encoders also check that the inferred ticks per count fit in 32 bits.
If a long interval exceeds that range, the reciprocal estimate is unavailable
and velocity uses the count-window path. This prevents a long pause from
wrapping into a falsely short, high-speed period. For a 600 MHz tick clock,
one count over more than about 7.16 seconds exceeds this period range; several
counts over the same interval can still yield a representable period per count.
The count-window path retains its usual low-count quantization limits.

For a clean edge-timed encoder around 10 counts/second, a possible trial is:

```cpp
#define ENCODER_VEL_WINDOW_US 20000UL
#define ENCODER_VEL_STOP_US 1000000UL
#define ENCODER_VEL_BLEND_COUNTS 8.0F
```

This favors period timing and allows a one-second stop delay. It is a trial
for that measurement regime, not a universal improvement or a preset for
sampled encoders. At much higher count rates, the default 10 ms / 300 ms /
4-count combination may be more responsive.

## Verify the estimate before tuning PI

Observe `encoder->readVelocityCps()` or the signed `encoderVelocity` value in
`ServoMotor::poll()` using temporary, throttled diagnostics. Raw encoder
velocity is before the servo's encoder-reverse correction; the local signed
value is after it. Compare with decoded count change divided by elapsed time,
first at constant speed and then through starts, stops and reversals. Avoid
printing every control cycle: serial logging itself can spoil the timing.

OnStepX's `:GXS1#` monitor (not routed by OCS) reports position error and normalized
**commanded** velocity percent. It is not direct measured encoder speed and
cannot by itself validate the estimator. A pulse generator or scope/logic
analyzer is useful for comparing accepted counts, physical pulse rate and
actual polling intervals.

| Symptom | Check first |
| --- | --- |
| Estimate repeatedly falls to zero while creeping | Legitimate count gaps versus stop timeout; missing transitions; inadequate resolution. |
| Speed is too high between isolated sampled count changes | Timing between reported changes; transport batching; counts per window; period weighting. |
| Speed jumps but position looks smooth | Velocity uses raw counts; encoder signal noise, quantization, timestamp jitter and blend. |
| Response is smooth but late | Window length, sampled-encoder transaction time, poll jitter and an overlong stop timeout. |
| Sign is wrong or reversals are unstable | Encoder sign, true versus inferred direction, and motor/encoder agreement. |
| Counts disagree at maximum speed | Encoder throughput, interrupt blackout, filtering, electrical edges and decoder choice. |

Test the lowest speed, maximum slew, both directions, a stationary shaft and
load changes with the normal network and accessory workload running. Then
raise `Vel Kp` cautiously, add limited `Vel Ki`, and retune the outer position
loop. An estimator that is convincing only at one speed is not ready for
strong velocity feedback.

[Advanced topics](README.md) | [Setup guides](../README.md)
