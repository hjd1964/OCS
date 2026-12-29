# Analog Measurement Setup

Use this guide to select an Analog channel and calibrate voltage, current, or
analog temperature readings. Configure only inputs fitted with a suitable
measurement circuit for the controller's voltage range.

## Select the connected channel

Choose the numbered Analog channel in [Config.h](../../Config.h). Available
channels depend on the board; they are not raw processor GPIO numbers.
For example:

```cpp
#define STAT_DC_VOLTAGE_ANALOG 1
#define STAT_DC_ANALOG_TO_VOLTAGE(x) (x*15.0F)
```

This selects Analog 1. The factor is an example for a circuit whose full-scale
input represents a 15 V supply. Use the scale of your actual measurement circuit.

## Set the conversion formula

In conversion formulas, `x` is the fraction of full-scale input: 0.0 at zero
and nominally 1.0 at full scale. The formula converts that fraction to the
quantity displayed by OCS. Full scale depends on the board's analog reference.

| Measurement | Formula to configure |
| --- | --- |
| Supply and battery voltage | `STAT_DC_ANALOG_TO_VOLTAGE(x)` |
| Supply and battery current | `STAT_DC_ANALOG_TO_CURRENT(x)` |
| Mains and auxiliary mains current | `STAT_MAINS_ANALOG_TO_CURRENT(x)` |
| Outside temperature | `WEATHER_SENSOR_T_ANALOG2DEGC(x)` |
| Indoor temperature | `THERMOSTAT_SENSOR_T_ANALOG2DEGC(x)` |

Replace the supplied `x*NAN` status placeholders. A formula is shared by the
measurements listed in its row, so those circuits need compatible scaling.
A sensor with a nonzero output at zero measured quantity may need an offset
as well as a multiplier.

## Compare with a known measurement

1. Rebuild and upload after assigning the input and formula.
2. Compare the displayed value with a known measurement.
3. Check a second input level to distinguish a scale error from an offset.
4. Adjust the conversion and repeat until the readings agree across the
   range you need.

If a reading is unavailable or shows `NaN`, check that the channel exists,
that it is assigned correctly, and that the formula no longer returns `NAN`.
Raw input queries are listed in the
[input command table](../reference/commands.md#controller-and-inputs).

## Analog sense thresholds

For an analog-capable Sense input used as an on/off detector, `THLD(n)` and
`HYST(n)` use a 0-1023 scale. This is different from the fractional `x` in the
measurement formulas above. Follow [Sense input setup](inputs.md#analog-thresholds)
to choose the threshold and check activation/release.

## SCT-013 current transformers

Custom SCT-013 measurement circuits need a formula matched to their sensitivity
and mains frequency. Use:

```cpp
analogInputs.readSct013(channel, frequency, sensitivity)
```

`channel` is the numbered Analog input, `frequency` is mains frequency in Hz,
and `sensitivity` is amps per volt RMS at the analog input, including the
sensor and circuit. The result is current in amps. When upgrading an older
formula, replace `analog.readSct013(...)` with `analogInputs.readSct013(...)`,
retaining the channel, frequency, and sensitivity values.

[Documentation home](../README.md)
