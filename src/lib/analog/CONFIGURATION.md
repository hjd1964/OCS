# Custom Analog Conversions

Channel selection, ordinary conversion formulas, and calibration belong in
[Analog measurement setup](../../../docs/setup/analog.md). Raw channel query encodings
are listed in [Input commands](../../../docs/reference/commands.md#controller-and-inputs).

## SCT-013 current transformers

Custom SCT-013 formulas can call:

```cpp
analogInputs.readSct013(channel, frequency, sensitivity)
```

`channel` is the numbered Analog input; `frequency` is mains frequency in Hz.
`sensitivity` is amps per volt RMS at the analog input, including the fitted
sensor and measurement circuit. The result is current in amps.

When upgrading an old custom formula, replace `analog.readSct013(...)` with
`analogInputs.readSct013(...)`, retaining the circuit's channel, frequency,
and sensitivity values.

[Library index](../README.md) | [Documentation home](../../../docs/README.md)
