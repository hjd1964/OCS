# Advanced Topics

Start with the [setup guides](../README.md). Follow their links here when you
need an advanced option, a timing budget, an integration contract, or a precise
failure rule. Basic wiring, ordinary configuration, and normal operation are
maintained in the setup guides.

## Motor control and motion

| Advanced topic | Use it for |
| --- | --- |
| [DC calibration and control loops](SERVO_CONTROL.md) | Automatic breakaway/holding tests, the optional velocity PI loop, and control-loop timing. |
| [Encoder velocity estimation](SERVO_ESTIMATOR.md) | Sample/edge timing, window and blend choices, and long pulse gaps. |
| [Roof PWM and sequencing](ROOF_CONTROL.md) | PWM/soft start, momentary Stop sequencing, and mount-parking handshakes. |
| [Dome search and failure handling](DOME_CONTROL.md) | Homing refinement, coordinated axis failures, backlash restoration, and AtHome precision. |
| [Task scheduling and hardware timers](ONTASK.md) | Scheduler priorities, backend allocation, timing limits, and profiling. |
| [Experimental encoder learning](SERVO_LEARNING.md) | Shared-library/OnStepX research; not selectable for OCS dome axes. |

## Custom hardware and integrations

| Advanced topic | Use it for |
| --- | --- |
| [Controller recovery and shared resources](CONTROLLER.md) | Shared PWM settings, clock acquisition/retries, Ethernet recovery, client slots, and operation without panels. |
| [Stepper driver wiring](STEPPER_DRIVER_WIRING.md) | STEP/DIR/enable, mode-pin mapping, SPI readback, fault connections, and legacy/TMCStepper availability. |
| [Custom serial mapping](SERIAL.md) | Extra USB channels, created UART objects, and transport latency. |
| [Sense edge cases and API](SENSING.md) | Startup/filter boundaries, interrupt-context reads, and extension registration. |
| [Custom analog conversions](ANALOG.md) | SCT-013 conversion calls and formula migration. |
| [Storage backends and commits](STORAGE.md) | Backend overrides, buffered writes, and immediate flash commits. |
| [Alpaca data and persistence](EQUIPMENT.md) | Weather data age, setpoint precision, and switch numbering/memory semantics. |
| [ASCII command protocol](COMMAND_REFERENCE.md) | Command encodings, replies, availability, and checksums. |

## Keeping one source for each topic

Put basic settings, wiring, checks, and recovery procedures in a setup guide.
Document an advanced option or implementation contract here once, and link to
its section where the guide needs it. Use links to other advanced topics or
command tables instead of copying their configuration tables or examples.

Describe the features OCS exposes; shared OnStepX library code does not by
itself add a feature or command to OCS.
