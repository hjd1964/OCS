# Stepper Driver Wiring

This reference covers STEP/DIR connections for OCS dome azimuth (axis 1)
and optional altitude (axis 2). Use [Dome setup](../DOME_SETUP.md) for scale,
current, speed, and motion checks. DC encoder-feedback drives use
[Servo setup](../SERVO_SETUP.md) instead.

OCS exposes standalone step/dir models and TMC2240 over SPI. Other TMC UART
or SPI implementations in the shared library are not selectable dome drivers;
their presence in `/lib` does not enable those interfaces in OCS.

## Legacy or TMCStepper implementation

The shared step/dir library has two implementations for configurable TMC
drivers. This distinction applies to register communication and features,
separately from the timer/PIO pulse generator:

| Shared-library choice | Legacy implementation | TMCStepper implementation |
| --- | --- | --- |
| Selection for applicable drivers | `DRIVER_TMC_STEPPER` undefined. | `DRIVER_TMC_STEPPER` defined. |
| Dependencies | Built-in SPI support; the legacy UART driver uses its separate `TMC2209.h` library. | External `TMCStepper.h` library. |
| StallGuard support | No load-measurement helper. | Supported driver classes can supply load measurements/telemetry and stall detection when `DRIVER_TMC_STEPPER_STALLGUARD` is also defined. |

These selectors test whether the macro is defined: defining it as OFF does
not select legacy. Remove/comment out the definition to leave it undefined.

**OCS dome axes currently expose neither set of configurable TMC classes.**
They use the generic standalone implementation or the dedicated TMC2240
implementation. Defining `DRIVER_TMC_STEPPER` does not add other TMC models
to OCS; its configuration validation and dome construction still restrict
the supported choices. TMC2240 remains on its dedicated software-SPI path
and does not require TMCStepper, despite its source living under `legacy/`.

StallGuard is motor-load measurement used for telemetry and load-based stall
detection, not homing. The helper is only available through supported
TMCStepper driver classes, so it is not currently exposed by OCS dome axes.
Defining its build macro alone does not enable it for OCS or TMC2240.
Use the configured physical home/limit inputs for dome position sensing.

## Common control signals

Replace `n` with 1 or 2. The selected controller pinmap determines the physical
connections. Module labels/header positions and socket compatibility must be
checked against the actual hardware.

| OCS assignment | Driver connection / interpretation |
| --- | --- |
| `AXISn_STEP_PIN` | STEP input; `AXISn_STEP_STATE` selects the active step level. |
| `AXISn_DIR_PIN` | Direction input; confirm physical direction with `AXISn_REVERSE`. |
| `AXISn_ENABLE_PIN` | Enable input; match `AXISn_ENABLE_STATE` to the module. |
| `AXISn_FAULT_PIN` | Optional driver fault output, with compatible controller input levels. |
| Signal ground | Common reference between controller and driver logic. |

The generic defaults derive axis STEP/DIR/enable pins from `RELAY13_PIN`
through `RELAY18_PIN`. Those names describe pin assignments, not suitable
motor-control hardware on every board. Check whether the selected pinmap
provides them and whether its output circuitry exposes appropriate logic
signals. Do not route step pulses through mechanical relay contacts.

Use the module's specified motor/logic supplies and a suitable power stage.
GPIO supplies control signals, not motor current. Check logic levels, enable
behavior, coil pairing, and connector orientation; disconnect power before
changing motor wiring.

Use native MCU pins for fast signals. PIO requires STEP on a valid native GPIO
below 32. Timing constraints are in [Platform notes](../PLATFORM_NOTES.md#timer-driven-stepdir-performance)
and [PIO timing](../PLATFORM_NOTES.md#capacity-and-timing).

## Mode-pin assignments

The same M0-M3 names serve different purposes depending on driver selection:

| OCS assignment | Standalone step/dir | TMC2240 SPI |
| --- | --- | --- |
| `AXISn_M0_PIN` | First mode input, where used. | SDI / MOSI. |
| `AXISn_M1_PIN` | Second mode input, where used. | SCK. |
| `AXISn_M2_PIN` | Third mode input or driver-specific decay control. | CSN / chip select. |
| `AXISn_M3_PIN` | Usually unused. | SDO / MISO. |

M0-M3 default OFF unless assigned by a pinmap or override. Match the fitted
module rather than assuming a socket routes these pins correctly.

## Standalone drivers

Match physical microstep straps and any controller-driven mode pins to
`AXISn_DRIVER_MICROSTEPS`. A fixed strap cannot also be driven to an
incompatible level. Set current on the module where that interface requires
it; SPI current settings do not configure a standalone driver.

For standalone TMC modules, choose the standalone model, such as `TMC2209S`,
rather than the UART model `TMC2209`. The generic driver uses M2 as decay
control for TMC2209S/TMC2225S/TMC2226S; not all three M pins select microsteps.
`AXISn_DECAY_PIN` supplies a separate decay output where applicable.

## SPI wiring and TMC2240 exceptions

Connect MOSI to module SDI, SCK to SCK, and MISO to SDO using the table above.
Each module needs its own chip select; compatible modules can share MOSI,
SCK, and MISO. Select the module's SPI operating mode. Its external CLK
input, if present, is distinct from SPI SCK.

TMC2240 uses the shared software-SPI implementation and needs no TMCStepper
library. All four signals are required even with status disabled: initialization
reads chip identity before allowing normal operation. TMC2240 UART and
StallGuard load measurements are not exposed by this implementation.

`TMC2240_RREF` describes the fitted IREF resistor, not an external current-sense
resistor. Its default is 12000 ohms, with a supported software range of
12000-60000 ohms. Override it in `Extended.config.h` only to match the fitted
hardware. `AXISn_DRIVER_RSENSE` does not set TMC2240 current. Internal
interpolation changes the driver's waveform, not the external step scale.

## Fault and home connections

A physical fault output uses the appropriate HIGH/LOW active level in
`AXISn_DRIVER_STATUS`; TMC2240 register monitoring uses ON. A driver DIAG
signal is not automatically a general fault or home indication: its configured
function and electrical level must match the input's purpose.
Use [Sense setup](../SENSING_NOTES.md) for home/limit polarity and filtering.

## Sources

- [OCS pin defaults](../../src/pinmaps/Pins.defaults.h) and the selected board pinmap
- [Dome axis construction](../../src/observatory/dome/Dome.axis.cpp) and
  [supported-model validation](../../src/Validate.h)
- [Generic mode/decay pins](../../src/lib/axis/motor/stepDir/generic/Generic.cpp)
- [TMC2240 implementation](../../src/lib/axis/motor/stepDir/tmc/legacy/tmc2240/Tmc2240.cpp)

[Advanced topics](README.md)
