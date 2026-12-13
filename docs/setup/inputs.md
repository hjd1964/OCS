# Switch and Sense Input Setup

Use this guide for roof limits, interlocks, mains detection, and dome home or
limit switches. Configure each input so OCS shows ON when the condition it
represents is present.

## Choose the connected input

A setting such as `ROOF_LIMIT_CLOSED_SENSE 2` selects board Sense channel 2,
not GPIO pin 2. Channels 1-8 keep their board numbering even if an earlier
channel is unused. Check the board's pinmap and connector labels.

Both roof limit channels must use native MCU pins. GpioEx inputs are rejected
at compile time. Avoid assigning one physical input to unrelated functions.

Dome settings work differently: `AXISn_SENSE_HOME`, `AXISn_SENSE_LIMIT_MIN`,
and `AXISn_SENSE_LIMIT_MAX` take an active level such as `LOW`, rather than a
channel number. Their pins are selected separately. Check those assignments
in the [dome guide](dome.md#limits-and-position-reference).

## Set the active level

The usual Sense input defaults are `INPUT_PULLUP` and active `LOW`. For a
switch on Sense 2 that closes to ground, the following settings in
[Extended.config.h](../../Extended.config.h) add a short debounce delay:

```cpp
#define SENSE2_INIT INPUT_PULLUP
#define SENSE2_ON_STATE (LOW | HYST(20))
```

Use `HIGH` for an input that should be active at a high electrical level.
Choose the bias/input mode appropriate to the circuit; a floating input is
unreliable. Check voltage compatibility before connecting a powered detector.

For a dome home input, a similar trigger is:

```cpp
#define AXIS1_SENSE_HOME (LOW | HYST(20))
```

## Add filtering only if needed

For a digital switch, `HYST(20)` requires 20 milliseconds of observed stability
before accepting a changed level. It can reduce contact bounce or chatter.
Start with a small value suitable for the switch and check both activation
and release. More filtering delays a real limit indication too; allow for the
mechanism's travel during that delay.

## Analog thresholds

Use threshold sensing only on an analog-capable pin. `THLD(n)` uses a 0-1023
scale, independent of the controller's ADC resolution. For example:

```cpp
#define SENSE2_INIT INPUT
#define SENSE2_ON_STATE (HIGH | THLD(512) | HYST(20))
```

This becomes active at a reading of 532 or more and inactive at 492 or less.
Between those levels it keeps its previous state. Here `HYST(20)` is a margin
in input counts, not milliseconds. Choose `LOW` instead if the lower reading
should be active. See [Analog measurements](analog.md) to check input levels.

## Check the result before using it

1. Rebuild and upload after changing input settings.
2. Activate and release the switch or detector while watching the relevant
   status indication. It must change in both directions.
3. Check the intended meaning: a closed roof must show its closed limit,
   a fully open roof its opened limit, and available mains its ON indication.
4. Confirm interlocks and Stop at a low movement speed before normal use.

| Problem | Check first |
| --- | --- |
| The indication works backward | Active `HIGH`/`LOW` setting and switch wiring. |
| It never changes | Channel/pin assignment, common ground, wiring, and whether the input exists on this board. |
| It flickers | Input bias, cable noise, contact bounce, and an appropriate small debounce value. |
| A limit reacts too late | Filtering delay, movement speed, and switch placement. |
| Dome initialization fails | Enabled home/limit settings and their assigned pins. |

For startup/sampling edge cases, see [Digital filtering](../reference/input-output.md#digital-filtering)
and [Analog boundaries](../reference/input-output.md#analog-thresholds). Extensions
using Sense directly should follow the [Sense API](../reference/input-output.md#library-behavior-for-extensions).

[Documentation home](../README.md)
