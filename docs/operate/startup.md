# Connect and check the observatory

Use this guide for an installed, configured OCS controller. For a new build,
start with [Controller setup](../setup/controller.md).

## Connect to OCS

Power the controller and connect to its configured Ethernet or WiFi network.
Open the controller's IP address in a browser and confirm the expected panels
appear. If its address has changed after an update, check
[saved network settings](../maintain/settings.md) and
[network setup](../setup/controller.md#connect-to-your-network).

For serial commands or an Alpaca client, follow
[Connection setup](../setup/connections.md) and the
[Alpaca configuration](../setup/controller.md#enable-the-panels-you-will-use).

## Check before opening

1. Confirm the displayed date and time. OCS does not automatically adjust for
   daylight saving; check the configured time display and zone. Scheduled
   closing uses the controller's clock.
2. Inspect the physical roof/shutter and dome positions. Confirm that end-switch
   indications agree with the mechanism. Recover an unknown roof position or
   lost dome reference before requesting normal movement.
3. Check mains and battery readings where fitted, weather readings, and combined
   safety status. Investigate missing or implausible readings using
   [Status monitoring](../setup/status.md) and [Weather setup](../setup/weather.md).
4. Check the current equipment power, lights, and thermostat setpoints. Saved
   power states and climate settings can be restored automatically after restart.
5. Confirm the movement area is clear and configured interlocks indicate that
   movement is permitted.

Continue with [Roof and shutter operation](roof.md) and, if fitted,
[Dome operation](dome.md). Test manual movement and Stop after wiring,
configuration, or firmware changes before relying on automatic actions.

## Finish a session

Use the installed mount-parking and roof/shutter closing procedure. If a dome
will be powered down, complete its [park procedure](dome.md#save-and-use-a-park-position)
before closing a shutter whose open indication is required by the dome lock.
Confirm the physical closing position and the displayed closed indication.
Check power outputs, lights, and climate settings for the required unattended
state, and leave OCS powered when it must continue monitoring or controlling
equipment. Allow [pending saves](../maintain/settings.md#pico-flash-eeprom)
to finish before removing controller power.

[Troubleshooting](../maintain/troubleshoot.md) | [Documentation home](../README.md)
