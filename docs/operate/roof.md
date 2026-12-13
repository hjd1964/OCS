# Open, stop, and close a roof or shutter

Use this guide after [Roof and shutter setup](../setup/roof.md) and the
[startup checks](startup.md). The same controls operate a configured
relay-driven dome shutter.

## Open and stop

1. Confirm the physical position agrees with the opened/closed indications.
   Both limits ON is an error; neither ON can mean the roof is between limits.
2. Check the configured interlock and mount-park indication. The mount's parked
   status is also checked before opening when that connection is configured.
3. Choose Open and watch the movement. Use Stop if movement or indications are
   unexpected. Confirm the fully-open indication before normal observatory use.

With safety auto-close enabled, Open is refused while conditions are unsafe.
Wait for safe conditions; the recovery override does not bypass this check.
If movement is blocked, follow [roof troubleshooting](../maintain/troubleshoot.md#roof-or-shutter).

## Close and confirm

Choose Close and monitor the full sequence. With park-before-close configured,
OCS waits for the required mount/interlock confirmation before moving the roof.
A close request can remain pending even if the mount refuses or does not reply;
Stop cancels the pending close. Resolve the cause if the park timeout expires.

Wait for movement to finish and confirm the closed indication matches the
physical roof/shutter. Command acceptance alone does not establish closure.

For a momentary opener, allow the active button press and configured delay to
finish before another operation. If a local control switch is fitted, hold it
for more than one second and release it before the next command; one long hold
issues one command.

## Automatic closing and recovery

Safety auto-close requests closure when configured weather or mains conditions
become unsafe. Closure still requires valid position, interlocks, and a working
drive. If scheduled closing is configured, check its current selection and the
controller clock: it requests closure at approximately **08:00**, once time is set.
Configuration and testing are in [Automatic closing](../setup/roof.md#automatic-closing).

If a recovery override is exposed, establish why normal movement is blocked
before using it. It bypasses normal interlock, position, and timing checks;
Stop clears it. The optional AutoClose plugin has separate override controls.
See [Override scope](../reference/roof-control.md#override-scope).

[Roof commands](../reference/commands.md#roof-or-shutter) | [Documentation home](../README.md)
