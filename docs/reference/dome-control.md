# Dome Homing and Motion Failure Handling

Physical reference setup and limit selection are in [Dome setup](../setup/dome.md).
Normal Goto/Sync use and parking are in [Dome operation](../operate/dome.md).
This page covers coordinated
motion, search refinement, and how OCS decides whether an operation completed.

## Coordinated motion and faults

A combined azimuth/altitude Goto validates both targets before starting either
axis. If the azimuth move starts but altitude cannot start, azimuth is aborted.
A partial start during Park also aborts the move and reports **Park failed**.

A motor fault on either axis aborts both enabled axes. The fault check runs
every 100 ms; actual stopping follows rapid-stop deceleration. A limit, fault,
or timeout can stop the mechanism without completing its requested operation.
An interrupted park reports **Park failed**; an interrupted switch search
reports **Home failed** and leaves the position reference unchanged.

## Homing refinement

An active home input initially sends the axis forward off the switch; an
inactive input sends it in reverse toward the switch. The search proceeds
through fast, slow, and fine passes, stopping at expected state changes before
each refinement. The initial timeout
is derived from `AXISn_SENSE_HOME_DIST_LIMIT` and slew rate; refinement passes
have their own time limit. Motion errors and motor faults still abort homing.

During recovery from Park failed, every enabled axis must have a home switch.
The failure is cleared only after all searches succeed. A failed or cancelled
search leaves Park failed in place. The manual recovery procedure for other
installations is in [Dome recovery](../operate/dome.md#everyday-operation-and-recovery).

## Park restoration and backlash

Invalid saved park coordinates, including coordinates outside the applicable
travel limits, cause Park failed at startup instead of restoring that position
reference. Continuous azimuth mode retains saved angles outside azimuth limits.

Unpark completes only after each enabled axis's alignment move finishes. A
failure or an alignment wait exceeding half a second aborts the move and
reports Park failed. Repeating Unpark after it is already unparked leaves
position and motion unchanged.

After a failed or stopped park, saved backlash compensation is restored once
movement stops, before the next move.

## Home status precision

Command status and Alpaca AtHome compare position with the configured home,
allowing for step rounding. Home is reported only after movement has stopped
and no home search is pending; an idle motor alone is not an AtHome indication.

For command framing and result codes, use [Dome commands](commands.md#dome).


If either dome servo powers down after a successful park in the current
session, Unpark requires a controller reboot. A dome loaded as parked after
reboot can restore normally. The saved park record is preserved.

[Documentation home](../README.md)
