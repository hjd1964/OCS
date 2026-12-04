# OnTask scheduling and platform support

OnTask runs OCS's periodic work, including relay timing, dome motor callbacks,
communications, sensor acquisition, and monitoring. Most tasks run through a
cooperative software scheduler. Selected tasks can use hardware timer
interrupts when the processor, Arduino core, and timer backend support them.

A platform HAL, a hardware timer backend, and a controller pinmap are separate
parts of board support. Having one does not imply that the others are present.

## Software scheduling

Software tasks run when the main loop or another task calls `tasks.yield()`
(also available as `Y`). Priorities range from 0, the highest, to 7, the lowest.
Tasks at the same priority are visited in rotation. A long callback must yield
periodically to let higher priority work run; it cannot be preempted by another
software task. A nested `tasks.yield()` serves only priorities above the
calling task, and OnTask prevents a callback from recursively running itself.

Periods can be specified in milliseconds, microseconds, or OnTask's
1/16 microsecond units. Software scheduling uses `millis()` or `micros()`;
fractional microseconds are rounded when a software task's period is set.
Requesting a fine period does not guarantee that the main loop will service
it at that resolution. Callback duration, other work, and time spent with
interrupts disabled all affect timing.

The default `TM_BALANCED` mode adjusts deadlines to maintain the requested
average cadence. `TM_MINIMUM` measures the next interval from callback start,
while `TM_GAP` measures it from callback completion. Missed periods are normally
skipped rather than queued indefinitely. A zero period disables the callback;
tasks can also run once or expire after a specified duration.

## Hardware scheduling

`tasks.requestHardwareTimer(handle, hwPriority)` tries to move an existing
task to a free hardware timer channel. The task must have a callback, repeat,
and have software priority 0. Success returns `true`; subsequent callbacks run
from a timer interrupt instead of the software poller. Removing the task stops
its timer and makes the logical channel available again.

Interrupt callbacks must be short and must not call `tasks.yield()`. Use only
operations suitable for interrupt context. The separate `hwPriority` argument
controls interrupt priority where the backend supports it; it is not the
software priority. Its interpretation is platform dependent.

OCS configures 32 task slots and four hardware channels. Those are configured
limits, not a count of timers guaranteed to be available. Relay timing and
dome motor tasks share the available channels. Other libraries and the Arduino
core can further limit availability. A hardware-timed task also occupies a task slot.

The current hardware backends clamp nonzero periods below 1 us to 1 us and
treat periods above about 134 seconds as stopped. Most extend the hardware's
interval range by counting several timer interrupts before invoking the task.
A stopped callback can still have an internal timer interrupt running so it
can adopt a new period. OnTask's 1/16 us period representation does not mean
that every backend has 1/16 us hardware resolution.

## Platforms with hardware timer backends

The channel counts below describe backend capacity before OCS's configured
limit and other timer users are taken into account. Timer resolution describes
the timebase used by the backend, not callback latency or maximum motor speed.

| Platform | Backend capacity | Timer resolution or period interface |
| --- | --- | --- |
| AVR ATmega168 and ATmega328P | 1 | 0.5 us at the assumed 16 MHz CPU clock |
| AVR ATmega1280 and ATmega2560 | 4 | 0.5 us at the assumed 16 MHz CPU clock |
| Teensy 3.x and 4.x | Up to 4 | Fractional microsecond periods through `IntervalTimer` |
| Selected STM32 parts | 4 | 0.25 us with a 4 MHz timer clock |
| ESP32 | Up to 4, depending on chip and availability | Nominal 0.0625 us with a requested 16 MHz timer clock |
| Renesas UNO R4 | Up to 4 | About 0.333 us with a 3 MHz timer clock |
| RP2040 with Arduino-Pico | Up to 4 alarms, normally 3 free | 1 us alarms, with fractions carried between intervals |
| RP2350 with Arduino-Pico | 4 | 1 us alarms, with fractions carried between intervals |

### AVR ATmega168 and ATmega328P

This backend uses the 16-bit Timer1 with a divide-by-eight prescaler. Only
OnTask channel 1 is implemented; requests for the other channels fail and
leave their tasks in software. Timer1 is taken over directly, so PWM and other
libraries using it can conflict. The backend ignores the interrupt priority
argument. The timer selector also recognizes ATmega168, although a complete
OCS configuration still needs suitable board support and enough memory.

### AVR ATmega1280 and ATmega2560

The Mega backend uses Timer1, Timer3, Timer4, and Timer5 for OnTask channels
1 through 4. Each runs at 2 MHz with a 16-bit counter and a software prescaler
for longer periods. These timers are configured directly and can conflict
with PWM or other timer users. The interrupt priority argument is ignored.

### Teensy

Teensy 3.0, 3.1/3.2, 3.5, 3.6, 4.0, 4.1, and MicroMod use the Teensyduino
`IntervalTimer` interface. The backend accepts fractional microsecond periods
and extends longer intervals with a software prescaler. It uses interval timer
resources separately from PWM and `tone()`, but another `IntervalTimer` user
can exhaust the available channels. Interrupt priority is passed to that
interface; actual resolution depends on the Teensy and core implementation.

### STM32

The STM32 backend covers F103xB, F303xC, F401xC, F411xE, F407xx, F446xx,
H723xx, H743xx, and H750xx. It uses STM32duino `HardwareTimer` objects with
part-specific timer assignments, a nominal 4 MHz count rate, and software
prescalers for longer periods. Another STM32 part does not automatically
inherit this backend. PWM, `tone()`, servo libraries, and other timer users
must be checked against the assignments in
[`HAL_STM32_HWTIMER.h`](../../src/lib/tasks/HAL_STM32_HWTIMER.h).

### ESP32

Arduino-ESP32 core versions before 3.x use the older numbered timer API;
versions 3.x and later use the frequency-based allocation API. Both backends
target a 16 MHz timer clock and use software prescalers for longer periods.
The chip's timer count and core reservations can prevent all four channels
from being available. Timer callbacks and shared updates use an ESP32 critical
section. The backends do not apply OnTask's interrupt priority argument.

### Renesas UNO R4

The `ARDUINO_ARCH_RENESAS_UNO` backend allocates GPT channels through
`FspTimer`. It expects a 48 MHz GPT source clock and divides it to 3 MHz.
Free GPT channels are tried first; additional requests can take channels
reserved for `analogWrite()`, removing PWM on pins sharing those channels.
Interrupt priority is mapped to `8 + hwPriority`, so callers must use a value
supported by that mapping. Allocation or initialization failure leaves the
task in software.

### RP2040

The RP2040 backend uses Earle Philhower's Arduino-Pico core and claims unused
alarms through the bundled Pico SDK. The chip has one timer with four alarms;
the core normally reserves one, leaving three for OnTask. Other libraries can
reduce availability. Each alarm has its own interrupt. Removing a task releases
its alarm, and failed allocation leaves the task in the software scheduler.
The free-running counter, its clock source, and PWM hardware are unchanged.

Deadlines have 1 us resolution, with fractional microseconds carried between
intervals to maintain the average rate. Late callbacks skip missed pulses
instead of producing a burst. A zero-period task suppresses callbacks while
an internal 1 ms alarm checks for a new period. Initialize, update, and remove
these tasks on the core running OnTask. Callbacks must be short and must not
yield. Flash operations and other code that disables interrupts can still
delay them. Conservative stepping limits remain until hardware measurements
justify increasing them. Arduino Mbed builds do not use this backend.

### RP2350

The Pico 2 backend uses the Earle Philhower Arduino-Pico core and Pico SDK
2.x APIs, on either Arm or RISC-V. It claims unused alarms on `TIMER1`, each
with its own interrupt, and releases them when tasks are removed. It leaves
the free-running counter and PWM hardware unchanged and respects alarms
already claimed through the SDK. Arduino-Pico uses `ARDUINO_ARCH_RP2040` for
both chip families, so the shared HAL checks `PICO_RP2350` first to select the Pico 2
HAL. The HAL uses the SDK watchdog for MCU reset on either core family.

Alarms have 1 us resolution. The backend carries fractional microseconds
between interrupts to preserve the requested average rate, advances deadlines
from the previous deadline, and skips overdue events without issuing a burst
of catch-up pulses. A stopped task keeps a 1 ms alarm so it can resume.
Initialize, update, and remove these tasks on the core running OnTask;
cross-core task access is not provided. Mbed builds are excluded from this
backend. A Pico 2 controller still needs a suitable pinmap and wiring, and
the existing conservative stepping limits require hardware measurements
before they can be increased.

## Platforms without a hardware timer backend

Arduino M0/SAMD and ESP8266 have platform HALs but no dedicated OnTask timer
backend in the current selector. RP2040 and RP2350 builds defining
`__MBED__`, unlisted STM32 parts, and other unrecognized timer targets also
select [`HAL_EMPTY_HWTIMER.h`](../../src/lib/tasks/HAL_EMPTY_HWTIMER.h).

The empty backend is a porting template. It does not configure a peripheral
or generate timer interrupts, and its timer initialization functions return
`false`. `requestHardwareTimer()` therefore fails without removing the task
or converting it to interrupt operation. The task remains available to the
software scheduler, provided the application continues calling
`tasks.yield()`. The same fallback applies when a real backend reports that
no timer can be allocated or initialized.

OCS relay initialization can report that it is using software timing, and
step/dir initialization can report `(no hardware timer!)`. These messages
depend on the enabled debug output. Software fallback can keep the application
running, but its greater latency and jitter can affect relay timing and
reliable dome step rate. It is not equivalent to a working hardware timer
backend. Roof limit inputs must still use native MCU pins; see
[Sense inputs](SENSING.md#roof-and-dome-considerations).

An entirely unknown platform also reaches the separate generic platform HAL
in [`HAL.h`](../../src/HAL/HAL.h), which emits an `Unknown Platform!` compiler
warning and identifies the MCU as `Generic (Unknown)`. These defaults do not
establish full board support: compilation and operation still depend on core
APIs, storage, GPIO, pin assignments, and timing requirements. The presence
of timer peripherals in a chip alone does not enable OnTask to use them.

## Timing diagnostics and source

Set `DEBUG` to `PROFILER` in `Extended.config.h` to enable the OCS task
profiler. Software task arrival statistics help identify scheduling delays;
runtime statistics show callback cost. Hardware statistics cover the timer
interrupt wrapper, including interrupts used by a software prescaler, rather
than measuring physical step pulse timing. Measure the output pins when
validating a controller's step rate and pulse width.

The scheduler and public API are in
[`OnTask.cpp`](../../src/lib/tasks/OnTask.cpp) and
[`OnTask.h`](../../src/lib/tasks/OnTask.h). The platform selection is in
[`HAL_HWTIMERS.h`](../../src/lib/tasks/HAL_HWTIMERS.h), and OCS's task and
channel limits are in [`Constants.h`](../../src/Constants.h).

[Advanced topics](README.md) | [Setup guides](../README.md)
