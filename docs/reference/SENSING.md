# Sense Filtering Edge Cases and API

For channel selection, active levels, debounce examples, and switch checks,
use [Sense input setup](../SENSING_NOTES.md). This page covers sampling,
threshold boundaries, registration, and interrupt-context reads.

## Digital filtering

Debounce measures stability of observed samples, not continuous electrical
stability. An observed change restarts the timer; a pulse entirely between
polls is invisible. Startup seeds the filtered state immediately from the
current input, so the debounce setting is not a startup holdoff.

## Analog thresholds

A zero threshold selects digital mode, including `THLD(0)`. In analog mode,
the filtered level becomes high at or above threshold plus hysteresis and low
at or below threshold minus hysteresis. The level is retained inside the band.
With zero hysteresis, a sample exactly at the threshold is treated as low.
At startup, the initial level is high only when the sample exceeds threshold.

Threshold/hysteresis use normalized 10-bit input values. Hysteresis is reduced
if needed to keep both edges within 0-1023. Analog hysteresis does not add a
time filter. For a worked configuration, see
[Analog threshold setup](../SENSING_NOTES.md#analog-thresholds).

## Roof and dome considerations

`sense.isOn()` polls its input. It may therefore access an expander bus, rather
than returning only cached state. Roof limit reads can occur in the relay
hardware-timer interrupt; this is why compile-time validation rejects GpioEx
roof limit assignments even for momentary drives or hidden roof panels.

Dome home-search direction uses the current home-sense result. Search staging
and failure handling are covered under [Homing refinement](DOME_CONTROL.md#homing-refinement).

## Library behavior for extensions

| API | Behavior |
| --- | --- |
| `sense.add()` | Registers an input and returns a handle. |
| `sense.isOn()` | Polls, applies any `sense.reverse()` inversion, then compares the filtered level with the active level. |
| `sense.changed()` | Polls and reports a change since the preceding call. |
| `sense.stableMillis()` | Returns digital stability time; returns zero for analog inputs. |
| `sense.reverse()` | Changes logical inversion independently of the configured active level. |

Disabled or invalid handles report inactive. OCS reserves slots 1-8 for the
numbered observatory inputs, even when an earlier channel is absent. Dome
home/min/max inputs register afterward; default capacity is 14. A configured
dome input that cannot register causes dome initialization to fail.

See [Sense.cpp](../../src/lib/sense/Sense.cpp) and
[Sense.h](../../src/lib/sense/Sense.h) for the implementation.

[Advanced topics](README.md) | [Setup guides](../README.md)
