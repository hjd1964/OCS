# Alpaca Data and Persistence

Use this page when interpreting data returned to software clients. User-facing sensor selection, setpoints, and power controls are covered in the [setup guides](../README.md).

## Weather readings through Alpaca

Alpaca sensor descriptions remain available before connecting and during a
temporary reading failure, once OCS has detected and registered the sensors.
If a registered sensor has no usable reading yet or a reading fails, Alpaca
reports that reading as unavailable. Measurements without the required sensors
are reported as unsupported, as is cloud cover when cloud monitoring is disabled.

Alpaca's `TimeSinceLastUpdate` reports seconds since the last valid sample.
It returns `-1` until the requested measurement has received valid data;
failed samples do not reset its age. Cloud cover and dew point use the older
of their two input readings. An empty sensor name returns the age of the most
recent valid sample across the weather measurements.

## Thermostat setpoint precision

Temperature settings keep their decimal degrees C values when saved and used.
For example, `:SH20.5#` sets heating to 20.5 degrees C. Fahrenheit website
entries are converted to degrees C for storage. The website rounds setpoints
to the nearest whole degree in the selected C or F units for display only;
humidity setpoints are also displayed as whole percentages.

## Power memory and Alpaca switch numbering

The named website controls, direct `:SRn,ON#` / `:SRn,OFF#` commands, and Alpaca
power switch controls update the remembered state of any matching power device
with memory enabled.
Timed and power-level commands do not change that remembered state.

Alpaca switch IDs start at zero and refer to the configured switch list, which
can also include lighting controls. They are separate from board relay numbers.

Requests need an ID made of digits within the configured switch list; missing or invalid IDs return an error without operating an output.

[Advanced topics](README.md) | [Setup guides](../README.md)
