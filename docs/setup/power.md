# Power Devices

The power panel provides named on/off controls for up to six devices.
Each device uses a controller relay channel. Configure the **Power Panel**
section of [Config.h](../../Config.h).

## Add a device

Set `POWER ON`. Assign each used device's relay, name, and memory preference:

```cpp
#define POWER ON
#define POWER_DEVICE1_RELAY 1
#define POWER_DEVICE1_NAME "Camera"
#define POWER_DEVICE1_MEMORY ON
```

Replace relay 1 with the channel connected to your device. Repeat with
`POWER_DEVICE2_...` through `POWER_DEVICE6_...` for additional devices. Leave
unused relay assignments `OFF`.

Keep device names to 39 characters or fewer. Command and Alpaca name replies
truncate longer names to the first 39 characters.

With memory enabled, restart restores the device's saved on or off state.
A device saved as on can turn back on automatically. With memory disabled,
startup follows the board's configured relay default. The storage upgrade clears
remembered states; see [Saved settings](../maintain/settings.md).

## Use and check the controls

Use the website's On/Off buttons and confirm the intended output responds.
Device numbers identify named equipment; relay numbers identify board
channels. Avoid assigning an equipment power control to a relay already used
for roof motion, lighting, or thermostat control.

Restart OCS and check the expected remembered states before leaving equipment unattended. Use the [command reference](../reference/commands.md#relays-and-power) for direct relay, timed-output, or power-level control. Memory behavior and Alpaca switch numbering are in the [equipment reference](../reference/equipment-api.md#power-memory-and-alpaca-switch-numbering).

[Documentation home](../README.md)
