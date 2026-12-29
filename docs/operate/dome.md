# Move, home, and park the dome

Use this guide for a configured dome after the [startup checks](startup.md).
Motor selection, position scale, limits, and shutter-lock testing are in
[Dome setup](../setup/dome.md). Configure a relay-operated shutter separately
using [Roof and shutter setup](../setup/roof.md).

## Establish or recover home

Stop and unpark the dome before requesting Home. If switches are fitted,
allow all search and refinement passes to finish. Without switches, Home
uses the existing reference; it cannot recover a lost position. To establish
a manual reference, place the stopped mechanism at its configured physical
home and choose Reset Home. Reset Home assigns coordinates without moving.

For the initial reference and switch checks, follow
[Limits and position reference](../setup/dome.md#limits-and-position-reference).
With the shutter lock enabled, the shutter must indicate fully open before
Goto, Home, Park, or Unpark. Resolve an initialization failure and restart
before trying these controls.

## Save and use a park position

1. Establish a reliable physical position reference.
2. Move to the position where you want the dome to rest and wait for it to stop.
3. Choose Set Park to save that destination.
4. Choose Park and wait for a successful parked indication before powering down.
5. Keep the mechanism at that physical position while power is off. After a
   normal parked restart, use Unpark to resume operation.

Set Park only saves a destination. Command acceptance or stopped motors alone
do not prove that parking succeeded. After independent movement, a settings
reset, or a failed park, reestablish the physical reference before relying on it.

## Everyday operation and recovery

Unpark before moving. Enter a decimal azimuth from 0 to 360 degrees and, when
fitted, an altitude from 0 to 90 degrees. Choose Goto to move. Wait for a home
search or parking operation to finish, or use Stop to cancel it before starting
another operation.

Sync assigns the target azimuth to the present position without moving it.
Use it only when the dome is stopped and unparked and you know its true bearing.
It does not change the altitude reference.

| Indication or problem | What to check or do |
| --- | --- |
| **Failed initialization!** | Check assigned pins, enabled home/limit inputs, driver/encoder wiring, and startup diagnostics; correct the cause and restart. |
| **Home failed** | Check the switch state, search direction, search distance/time, limits, and motor faults. Resolve the cause before searching again. |
| **Park failed** | If every enabled axis has a home switch, run Home successfully. Otherwise place the stopped dome at physical home and choose Reset Home. Then save a new park position. |
| Movement is refused | Check parked state, shutter-open indication, limits, and whether another operation is still active. |
| The reported angle disagrees with the dome | Check scale and direction, then reestablish the physical reference. |

For advanced diagnostics, see [Homing refinement](../reference/dome-control.md#homing-refinement),
[Coordinated motion failures](../reference/dome-control.md#coordinated-motion-and-faults),
and [Park restoration](../reference/dome-control.md#park-restoration-and-backlash).
For command control, see
[Commands](../reference/commands.md#dome).


If either dome servo powers down after a successful park in the current
session, Unpark requires a controller reboot. A dome loaded as parked after
reboot can restore normally. The saved park record is preserved.

[Documentation home](../README.md)
