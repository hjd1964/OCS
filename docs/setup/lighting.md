# Observatory Lighting

OCS controls warm-room and observing-room lights separately, with optional
outside lighting and an addressable LED strip. Configure the **Lighting Panel**
section of [Config.h](../../Config.h).

## Relay-controlled lights

Set `LIGHT ON` and assign the relay channels you use:

| Setting | Light |
| --- | --- |
| `LIGHT_WRW_RELAY` | Warm-room white. |
| `LIGHT_WRR_RELAY` | Warm-room red. |
| `LIGHT_ORW_RELAY` | Observing-room white. |
| `LIGHT_ORR_RELAY` | Observing-room red. |
| `LIGHT_OUTSIDE_RELAY` | Outside floodlight. |

For example, `LIGHT_WRW_RELAY 3` assigns relay 3 to warm-room white lights.
Leave absent lights `OFF`. `LIGHT_SW_SENSE` optionally assigns a local switch
input for the warm-room lights.

Without an LED strip, reported room modes follow the relay states, including
changes made through the local switch or direct relay commands.

## Addressable LED strips

Set `LIGHT_STRIP_DATA_PIN` to the strip's data pin and `LIGHT_STRIP_COUNT` to
its number of LED controller chips. The data-pin setting is a hardware pin,
unlike the numbered relay assignments above.

`LIGHT_STRIP_WR_RANGE` and `LIGHT_STRIP_OR_RANGE` select inclusive, zero-based
ranges for the two rooms. For a 16-controller strip, `{0,7}` and `{8,15}` give
eight controllers to each room. Each range must start at or before its end,
with both numbers between `0` and `LIGHT_STRIP_COUNT-1`. For an eight-controller
strip, for example, use `{0,3}` and `{4,7}`. Invalid ranges prevent the build
when strip lighting is enabled.

If a relay supplies strip power, assign `LIGHT_STRIP_POWER_RELAY`. It must be
on for the strip to light; room modes report off while strip power is off.
Use a strip type supported by your configured OCS build.

## Choose a room mode

Room modes are `OFF`, `DIM`, `RED`, and `WHITE`. `DIM` provides dim red on the
addressable strip. Selecting `DIM` does not dim relay-controlled lights.

Alpaca exposes each available room color as a switch. Turning a color on selects
that room mode. Turning a color off only affects the room if that color is active.

Check each room independently and confirm the outside light's assignment.
Commands `:GLW#` and `:GLO#` read room modes; `:SLW,RED#` and `:SLO,OFF#`
are example changes. See [Commands](../reference/commands.md).

[Documentation home](../README.md)
