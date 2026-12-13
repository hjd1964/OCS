# Platform Notes

These notes describe the shared platform HALs and timing backends in OCS.
A processor HAL, a hardware timer backend, and a controller pinmap are separate
parts of support. A recognized processor still needs a suitable Arduino core,
pinmap, wiring, memory, and configuration for the intended features.

## Hardware timers and resolution

OnTask expresses periods in units of 1/16 us (62.5 ns). That is the period
representation, not a promise of 62.5 ns hardware resolution. The table gives
the backend's timer timebase or interface. Interrupt latency, time spent with
interrupts disabled, and callback execution add timing error beyond that grid.
Long periods can also be quantized by software prescaling.

| Platform recognized by the HAL | OnTask hardware timer backend | Backend capacity | Timer resolution / interface |
| --- | --- | --- | --- |
| AVR ATmega328P | Timer1, 2 MHz at the assumed 16 MHz CPU clock | 1 | 0.5 us |
| AVR ATmega1280 / ATmega2560 | Timer1, Timer3, Timer4, Timer5 at 2 MHz | 4 | 0.5 us |
| Teensy 3.0, 3.1/3.2, 3.5, 3.6 | Teensyduino `IntervalTimer` | Up to 4 | Fractional us; physical resolution depends on the processor, bus clock, and core |
| Teensy 4.0, 4.1, MicroMod | Teensyduino `IntervalTimer` | Up to 4 | Fractional us; physical resolution depends on the clock and core |
| STM32F103xB, F303xC, F401xC, F411xE, F407xx, F446xx | STM32duino `HardwareTimer`, nominal 4 MHz | 4 | 0.25 us |
| STM32H723xx, H743xx, H750xx | STM32duino `HardwareTimer`, nominal 4 MHz | 4 | 0.25 us |
| ESP32 with Arduino-ESP32 2.x or 3.x API | Arduino hardware timers, requested 16 MHz | Up to 4; chip/core dependent | Nominal 0.0625 us |
| Arduino UNO R4 WiFi (RA4M1) | Renesas `FspTimer` GPT, 3 MHz | Up to 4 | About 0.333 us |
| RP2040, Arduino-Pico | SDK hardware alarms on the system timer | Up to 4; normally 3 free | 1 us, with fractional us carried between intervals |
| RP2350, Arduino-Pico, Arm or RISC-V | SDK hardware alarms on TIMER1 | 4 | 1 us, with fractional us carried between intervals |
| Arduino M0 / SAMD | No dedicated backend selected | 0 | Cooperative software scheduling |
| ESP8266 | No dedicated backend selected | 0 | Cooperative software scheduling |
| RP2040 / RP2350 with `__MBED__` | No dedicated backend selected | 0 | Cooperative software scheduling; PIO motor backend unavailable |

The timer selector additionally recognizes ATmega168, but the platform HAL
selector does not list it separately. Similarly, the Renesas timer backend
recognizes UNO R4 builds generally, while the explicit platform HAL selection
is for UNO R4 WiFi. Timer backend code alone does not establish full board support.
Unlisted STM32 parts and unknown targets do not automatically inherit a working
hardware timer backend.

OCS enables four logical hardware timer channels. The watchdog uses channel 1,
relay timing uses channel 2, and dome axes use the remaining channels when
available. The shared backend capacity is different from available motor
channels. Existing timer motors request hardware timers for axes 1 and 2;
PIO motor capacity is separate from those timer channels. OCS exposes two
dome axes; the shared PIO library can drive four motors on RP2040 or six on
RP2350 when reused by an application supporting that many axes.

On a failed hardware timer request, OnTask leaves the task in software. Its
callbacks then depend on `tasks.yield()` and main-loop load. The software path
uses `millis()` / `micros()` and rounds fractional us periods; it has no fixed
interrupt deadline. See [OnTask](../../src/lib/tasks/OnTask.h) for the scheduler API and
[the timer selector](../../src/lib/tasks/HAL_HWTIMERS.h) for backend selection.

### Resource and core considerations

- AVR and STM32 timer assignments can conflict with PWM and other libraries.
  The STM32 assignments vary by part; check
  [the backend](../../src/lib/tasks/HAL_STM32_HWTIMER.h) before sharing timers.
- Teensy uses `IntervalTimer` resources; other users of that API can exhaust
  them. ESP32 timer availability depends on the chip and other timer users.
- The UNO R4 backend tries free GPT channels first, then PWM-reserved channels.
  Taking a PWM channel removes `analogWrite()` on pins sharing that channel.
- Arduino-Pico normally reserves one RP2040 alarm, leaving three for OnTask.
  RP2350 uses TIMER1, leaving the core's default TIMER0 alone. Both backends
  respect SDK alarm claims and release alarms when tasks are removed.
- RP timer tasks must be initialized, updated, and removed on the OnTask core.
  Fractional deadline accumulation preserves average cadence; late events are
  skipped without a burst of catch-up callbacks. Flash operations and interrupt
  masking can still delay callbacks.

## Timer-driven step/dir performance

The shared library's `HAL_MAXRATE_LOWER_LIMIT` is the OnStepX SQUARE-mode
goto reference period in us per physical STEP, before microstep-mode scaling.
OCS dome speeds are configured separately with `AXISn_SLEW_RATE_DESIRED`;
the OnStepX mount goto limiter is not part of OCS. The reciprocal below is a
configuration reference, **not a measured sustained step rate**. It does not
establish an independent per-axis throughput guarantee under full load.

| Platform / condition | SQUARE reference (us/step) | Reciprocal (kstep/s) |
| --- | ---: | ---: |
| ATmega328P / ATmega1280 / ATmega2560 | 76.8 | 13.0 |
| Arduino M0 / SAMD | 40 | 25.0 |
| ESP8266 | 60 | 16.7 |
| UNO R4 WiFi | 60 | 16.7 |
| ESP32, `CAN_PLUS == OFF` | 40 | 25.0 |
| ESP32, `CAN_PLUS != OFF` | 60 | 16.7 |
| STM32F103 | 34 | 29.4 |
| STM32F303 | 20 | 50.0 |
| STM32F401 / F411 | 20 | 50.0 |
| STM32F407 / F446 | 14 | 71.4 |
| STM32H723 / H743 / H750 | 1.5 | 666.7 |
| Teensy 3.0 / 3.1 / 3.2 HAL, CPU below 72 MHz | 28 | 35.7 |
| Same HAL, CPU 72 to below 96 MHz | 14 | 71.4 |
| Same HAL, CPU 96 to below 120 MHz | 12 | 83.3 |
| Same HAL, CPU at least 120 MHz | 10 | 100.0 |
| Teensy 3.5 | 12 | 83.3 |
| Teensy 3.6, CPU below 180 MHz | 4.8 | 208.3 |
| Teensy 3.6, CPU 180 to below 240 MHz | 2.6 | 384.6 |
| Teensy 3.6, CPU at least 240 MHz | 2 | 500.0 |
| Teensy 4.0 / 4.1 / MicroMod | 1.5 | 666.7 |
| RP2040 / RP2350, existing timer motor backend | 76.8 | 13.0 |

The CPU bands describe the HAL's conditional constants, not a recommendation
to overclock a board. Several STM32 constants explicitly assume Fastest (`-O3`)
optimization. The RP timer constants remain conservative pending physical
measurements; PIO uses a separate limit described below.

For the existing shared timer motor backend:

- SQUARE needs two motor callbacks per STEP. Hardware timer backends clamp
  nonzero callback periods below 1 us to 1 us. That gives an ideal upper bound
  of 500 k physical STEP/s in SQUARE with a microstep ratio of 1, even where
  the reference table's reciprocal is higher. CPU load can lower it further.
- The goto limiter divides the reference period by 1.6 for PULSE or DEDGE.
  For example, 40 us becomes 25 us, a 40 kstep/s reference. This changes the
  requested limit, not the processor's measured capacity. DEDGE also requires
  an appropriately configured driver.
- PULSE width depends on the ISR path and GPIO implementation. Driver
  initialization checks its timing requirement against `HAL_PULSE_WIDTH`
  for axes 1/2, or the 2 us allowance for auxiliary axes. Several HAL widths
  are estimates. Teensy 4.x and STM32H7 set `HAL_PULSE_WIDTH` to zero, which
  rejects known driver pulse requirements on axes 1/2 in PULSE mode; use SQUARE.
- Larger slew microsteps reduce physical STEP demand. A ratio of four means
  each pulse advances four tracking-coordinate steps; it does not multiply
  the physical pulse rate. Goto limits account for the configured ratios.

Timer resolution, STEP width, maximum callback rate, and angular slew speed
are different quantities. Convert a physical pulse rate to angular speed
using the motor's active microstep setting and the drive's reduction ratio.
For servo motors, scheduler timing is only part of performance; see the
[servo setup guide](../setup/servo.md) for feedback, encoder, and PWM requirements.

## RP2040 / RP2350 PIO step/dir

`StepDirPio.cpp/.h` define `StepDirPioMotor`, an opt-in backend for Arduino-Pico.
The existing `StepDir.cpp/.h` are independent. Add to `Config.h`:

```cpp
#define STEP_DIR_PIO ON
#define STEP_WAVE_FORM SQUARE
```

PIO supports SQUARE and PULSE. Both edges run in PIO, so SQUARE does not double
CPU interrupts. SQUARE produces approximately equal active/inactive times;
PULSE uses a fixed active width bounded by the driver minimum. Both modes
enforce minimum active and inactive widths, including auxiliary drivers
requiring pulses longer than 2 us. DEDGE is not supported by this backend.

### Capacity and timing

| Platform | Maximum local PIO step/dir motors | State machines used at capacity | Pulse-engine timebase |
| --- | ---: | ---: | --- |
| RP2040 | 4 | 8 across 2 PIO blocks | Approximately 8 MHz / 125 ns |
| RP2350 | 6 | 12 across 3 PIO blocks | Approximately 8 MHz / 125 ns |

`STEP_DIR_PIO` selects PIO for both configured OCS step/dir dome axes.
Servo axes keep their existing backend. The shared library supports additional
axis numbers when used by another application. Any combination of axis numbers 1 through 9 is allowed;
configurations exceeding the chip's capacity are rejected at compile time.
STEP must be a native, valid GPIO below 32. Controller pins and drivers are
otherwise configured normally.

Each motor claims two state machines on one block: a finite pulse generator
and an independent emitted-edge counter running at the system clock. The
programs share 24 instruction words per used block. IRQ0 uses a shared handler;
blocks with an exclusive IRQ0 owner are skipped. RP2350B blocks whose GPIO
base excludes STEP are also skipped, preserving other libraries' mappings.
No DMA channel is claimed. Other PIO users can reduce capacity; unavailable
resources or state-machine initialization errors cause initialization to fail,
release claimed resources, and leave STEP inactive.

The pulse divider targets 8 MHz on either chip. The code uses the quantized
divider when calculating pulse widths and rate limits. Each active/inactive
minimum is rounded up to a whole pulse-engine tick, with a floor of four ticks
(about 0.5 us). The period limit also includes nine block-header ticks and is
rounded upward to OnTask's 1/16 us units.

At exactly 8 MHz, the calculated limits are:

| Driver timing requirement | Minimum width ticks | Clamped period (us/STEP) | Physical STEP/s per motor |
| --- | ---: | ---: | ---: |
| TMC2209, 103 ns | 4 | 2.125 | About 470,588 |
| A4988, 1 us | 8 | 3.125 | 320,000 |
| DRV8825, 2 us | 16 | 5.125 | About 195,122 |
| RAPS128, 7 us | 56 | 15.125 | About 66,116 |

These are calculated engine limits for either waveform, not hardware benchmark
results. Pulse blocks cover approximately 1 ms at high rates, giving roughly
1,000 refill interrupts/s per active motor rather than an interrupt per edge.
Actual aggregate throughput with four or six motors still needs measurement.
Reported rates include the active microstep ratio: for example, 470,588
physical STEP/s at ratio four represents about 1.88 million tracking steps/s.

The PIO backend reports its calculated capacity through
`getFrequencyStepsMax()`. OCS dome motion still uses its configured degrees/s
limits. The shared backend applies OnTask PPS correction and carries block
rounding remainders to preserve average rate. PPS correction does not remove the
individual edge timebase's quantization.

### Motion state and fault handling

Position counts emitted edges; queued edges reserve the remaining target
distance. Coordinate, direction, and microstep changes stop and drain pending
motion first. Rate changes preserve phase bounded to one period. Stopping
during an active pulse holds it for at least the driver's pulse width before
forcing inactive.

Service/refill checks latch a driver fault and stop motion when the controller
heartbeat is older than 100 ms or an edge-count discrepancy is detected. This
is checked when service/refill runs, not an independent 100 ms hardware cutoff
during a long low-rate delay. Faults clear backlash motion and logically disable
the motor so Axis can finish aborting. The fault handler retains holding
current; explicitly disable to release it. Reboot after diagnosing a latched
fault. All motor API calls must stay on the initialization core.

## Performance verification

Use `DEBUG PROFILER` in `Extended.config.h` to inspect task execution cost and
scheduling delays. Profiler statistics do not measure physical STEP timing.
Measure STEP/DIR with a scope or logic analyzer under the intended load,
including communications, guiding, encoder handling, and all active motors.
Confirm pulse widths, direction setup, tracking cadence, exact goto completion,
Stop/disable, backlash, and microstep changes with motors only before mounting.

PIO has host simulation checks for both waveform modes, four/six concurrent
library motors, edge accounting, timing transitions, fault handling, and resource
rollback. Run these on Windows with Python 3, MSVC and the Windows SDK:

```text
python tests/stepDir/check_pio.py
```

The integration has also been cross-checked with Arduino-Pico for RP2040 and
RP2350 Arm/RISC-V. Simulation and compilation do not establish sustained
physical performance; PIO still needs bench verification.

## Sources

- [Platform HAL selector](../../src/HAL/HAL.h) and the platform headers it includes
  define processor selection, goto reference periods, and pulse-width allowances.
- [Timer backend selector](../../src/lib/tasks/HAL_HWTIMERS.h) and
  [OCS constants](../../src/Constants.h) define timer support and enabled channels.
- [Timer step/dir motor](../../src/lib/axis/motor/stepDir/StepDir.cpp),
  [PIO motor](../../src/lib/axis/motor/stepDir/StepDirPio.cpp), and
  [driver timing table](../../src/lib/axis/motor/stepDir/StepDirDriver.cpp)
  define waveform generation and timing requirements.
- [Dome motor selection](../../src/observatory/dome/Dome.axis.cpp) selects the
  configured backend; [dome setup](../setup/dome.md) describes OCS configuration.

[Speed and load checks](../setup/platform.md) | [Documentation home](../README.md)
