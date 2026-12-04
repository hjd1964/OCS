# Roof PWM and Control Sequencing

The normal drive choices, end switches, interlocks, manual checks, and closing
schedule are in [Roof/shutter setup](../ROOF_SETUP.md). Use this page for PWM
configuration and the sequencing of an opener or mount-parking handshake.

## PWM drive and soft start

For a compatible DC output, configure the complete group:

| Setting | Requirement |
| --- | --- |
| `ROOF_POWER_RELAY` | The output that controls drive power. |
| `ROOF_POWER_PWM_FREQUENCY` | 1-100 Hz. |
| `ROOF_POWER_PWM_POWER` | 10-100% duty. |
| `ROOF_POWER_PWM_SOFTSTART` | Optional soft start; requires the complete PWM configuration. |
| `ROOF_MOTOR_RELAY_MOMENTARY` | `OFF` for PWM drive control. |

Partial PWM configurations are rejected at compile time. The on/off and
momentary-opener arrangements are covered in the setup guide.

## Button press and stop sequencing

A Stop request during a button press lets the current press finish, waits
`ROOF_INTERLOCK_POST_MOVE_TIME`, then sends the configured Stop pulse. New
Open/Close requests are rejected until this sequence finishes.

For a momentary opener with a Stop relay and `ROOF_POWER_RELAY OFF`, an
interlock fault, stuck starting-limit switch, or travel timeout sends a Stop
command. The fault indication remains available for diagnosis.

## Mount-parking handshake

| Event | Result |
| --- | --- |
| Close arrives while roof motion or a motor relay is active | Rejected before requesting mount parking. |
| Close repeats during a park wait | Continues the existing request. |
| Serial park request is rejected or unanswered | Cancels that close request and records the mount-parking error. |
| OCS cannot monitor park completion | Rejects the close request before sending a park signal. |

For assigning the connection, confirmation input, and timeout, use
[Park-before-close setup](../ROOF_SETUP.md#power-and-interlocks).

## Override scope

The roof recovery override bypasses the normal interlock, position, and timing
checks, but not the refusal to open while safety auto-close reports unsafe.
Stop clears the roof override. The AutoClose plugin maintains separate
controls; their protocol is documented once in
[AutoClose commands](COMMAND_REFERENCE.md#autoclose-plugin).

[Advanced topics](README.md) | [Setup guides](../README.md)
