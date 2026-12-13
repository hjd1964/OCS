# Roof and Shutter Setup

Use the **Roof/Shutter Control Panel** section of [Config.h](../../Config.h) for
a roll-off roof or a relay-operated dome shutter. Set up and check manual
movement before enabling automatic closing.

## Select the drive arrangement

Set `ROOF ON`, then assign `ROOF_MOTOR_OPEN_RELAY` and `ROOF_MOTOR_CLOSE_RELAY`
to the connected channels:

| Drive arrangement | Configuration |
| --- | --- |
| Separate open/close motor outputs | Different relays; `ROOF_MOTOR_RELAY_MOMENTARY OFF` keeps the selected output on during travel. |
| Automatic opener with separate command buttons | Different command relays; `ROOF_MOTOR_RELAY_MOMENTARY ON`. |
| Automatic opener with one shared button | The same relay for open and close, with momentary mode. Position must be known to select direction. |

For a momentary opener, set `ROOF_MOTOR_PRESS_TIME` to the required button-press
duration in seconds. Assign `ROOF_MOTOR_STOP_RELAY` if the opener has a separate
Stop input.

Example for separate motor outputs and two end-position switches:

```cpp
#define ROOF ON
#define ROOF_MOTOR_OPEN_RELAY 1
#define ROOF_MOTOR_CLOSE_RELAY 2
#define ROOF_MOTOR_RELAY_MOMENTARY OFF
#define ROOF_LIMIT_OPENED_SENSE 1
#define ROOF_LIMIT_CLOSED_SENSE 2
```

These numbers are examples. Use the actual connected channels and avoid
assigning those relays to other equipment controls.

## Confirm end positions and travel time

Both roof limits must use native MCU inputs; GpioEx assignments cause a
compile-time error. Set their channel polarity as described in
[Sense input setup](inputs.md).

Check that the opened limit is ON only at fully open and the closed limit is
ON only at fully closed. Both ON together is an error. Neither ON can mean the
roof is between limits; after a reset, OCS may not know its position.

Measure a full movement and set `ROOF_TIME_AVG` to its duration in seconds.
Set `ROOF_TIME_TOL` to the allowed additional travel time and
`ROOF_LIMIT_SENSE_FAIL_TIME` to allow the starting switch to release.
Account for any switch filtering delay when checking where motion stops.

## Power and interlocks

Assign `ROOF_POWER_RELAY` if OCS controls drive power. For ordinary on/off
control, leave the PWM settings and soft start `OFF`. A compatible DC output
can use the [PWM options](../reference/roof-control.md#pwm-drive-and-soft-start);
mechanical relays and opener button inputs use on/off control.

If fitted, `ROOF_INTERLOCK_SENSE` must be ON to permit movement. Set
`ROOF_INTERLOCK_PRE_MOVE_TIME` and `ROOF_INTERLOCK_POST_MOVE_TIME` for the
interlock/opener's required delays. Verify the actual permission indication.

For park-before-close, enable `ROOF_MOUNT_PARK_BEFORE_CLOSE`, provide a
[serial/network mount connection](connections.md#connect-a-mount-for-park-before-close)
or `ROOF_MOUNT_PARK_RELAY`, and set `ROOF_MOUNT_PARK_TIMEOUT`. OCS also needs
confirmation through the configured interlock or mount connection. Selecting
the option alone does not establish that the mount is parked.

A close request stays pending until confirmation or `ROOF_MOUNT_PARK_TIMEOUT`,
even if the mount refuses the park command or does not reply. OCS logs a warning
and continues checking; it only moves the roof once the configured interlock and
mount status permit it. Stop cancels the pending close. Failed mount status
queries pause further status queries for five seconds before trying again.

## Test manual movement

1. Upload the configuration and confirm the roof's displayed end-position
   indication agrees with its physical position.
2. Use Open and check the movement direction and starting-switch release.
   Check Stop before allowing normal full travel.
3. Check that the fully-open switch stops/identifies the correct end position.
   Repeat for Close and the closed switch.
4. Test each configured interlock and park-before-close sequence. A mount
   connection's parked indication is also checked before opening.
5. Resolve unknown position, timing errors, or unexpected movement before
   enabling automatic closing.

`ROOF_ACTUATE_SENSE` can assign a local momentary control switch. Hold it for
more than one second, then release before the next command. A long hold issues
one command. On a momentary opener, allow an active button press and the
configured delay to finish before another operation.

## Automatic closing

Set `ROOF_AUTOCLOSE_SAFETY ON` to request closing when combined safety status
becomes unsafe. First configure and check [Weather sensors](weather.md)
and any [mains monitor](status.md), then test the complete closing
response. Closure still depends on valid position, interlocks, and an operating
drive. Mains-only safety monitoring is supported.

With safety auto-close enabled, Open is refused while conditions are unsafe.
The recovery override does not bypass that check. Wait for safe conditions
before requesting Open again.

`ROOF_AUTOCLOSE_DAWN` displays scheduled closing and
`ROOF_AUTOCLOSE_DAWN_DEFAULT` selects its startup state. Closing is requested
at approximately **08:00 on the controller's clock** once its time is set.
Check the clock before enabling this option.

## If movement is blocked or fails

| Problem | What to check |
| --- | --- |
| Unknown position | Physical roof position, end switches, and saved travel estimate. A longer timeout does not establish position. |
| Both limits ON | Switch wiring and active-level settings. |
| Early/late travel error | Actual travel time, starting-switch release, and end-switch operation. |
| Mount-parking error | Mount connection/relay, park confirmation, interlock, and timeout. |
| Open while unsafe | Weather/mains readings and the configured safety thresholds. |

`ROOF_USER_SAFETY_OVERRIDE` displays the recovery override button. Use it
only after establishing why normal movement is blocked; it bypasses normal
interlock/position/timing checks. Stop clears it. The optional AutoClose plugin
has separate override controls.

For opener behavior, see [Stop sequencing](../reference/roof-control.md#button-press-and-stop-sequencing).
For a mount that does not finish parking, see
[Park-request handling](../reference/roof-control.md#mount-parking-handshake).
Continue with [Roof and shutter operation](../operate/roof.md) for normal use,
or [Troubleshooting](../maintain/troubleshoot.md#roof-or-shutter) for recovery.
Command encodings are in [Commands](../reference/commands.md#roof-or-shutter).

[Documentation home](../README.md)
