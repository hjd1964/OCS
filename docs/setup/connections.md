# Serial Connection Setup

Use this guide when connecting a computer, telescope mount, GPS receiver, or
serial encoder bridge. Normal website control only needs the network connection
in [Controller setup](controller.md).

## Plan the ports before wiring

Assign a separate hardware port to each independent device. A command channel,
mount, GPS, encoder bridge, and debug output must not compete for the same
UART. A port name such as `Serial1` has board-specific pins; check your pinmap.

For example, enabling command B on OCS3/OCS4 uses `Serial1`. That port is then
unavailable for a separate GPS or mount connection. Detailed board mappings
and optional USB ports are in the [port mapping details](../reference/transports.md#board-mappings-and-extra-usb-ports).

For a UART connection, match the signal voltage and baud rate, connect device
TX to controller RX, and connect signal grounds. Connect controller TX to
device RX when replies or commands are required. Use a suitable transceiver
for RS-232 or RS-485 equipment. USB serial connects to a host computer rather
than providing another TTL UART on GPIO pins.

## Connect a computer for commands

1. Use the board's normal command port, `SERIAL_A`, usually USB `Serial`.
   Its `SERIAL_A_BAUD_DEFAULT` normally selects 9600 baud.
2. If you need another wired command channel, enable `SERIAL_B_BAUD_DEFAULT`
   or `SERIAL_C_BAUD_DEFAULT` only where the board exposes that port.
3. Open a serial terminal at the configured baud rate and send `:IN#`.
4. Confirm a firmware-version reply ending in `#` before sending equipment
   commands. Keep debug output on a separate port when enabled.

The full command list is in [Commands](../reference/commands.md).

## Connect a mount for park-before-close

For a UART connection, set `SERIAL_ONSTEP` to a free hardware port such as
`Serial1`. The default baud rate is 9600; set `SERIAL_ONSTEP_BAUD` in
`Extended.config.h` if the mount uses another rate.

For a network connection, set `SERIAL_ONSTEP NETWORK_STATION` and configure
`STA_NAME`/`STA_TARGET` in `Extended.config.h` for the mount's hostname/address.
This connection does not consume a local UART.

Follow [Roof/shutter setup](roof.md#power-and-interlocks) to enable
parking and check that OCS receives a parked indication. Test the complete
park-before-close sequence before relying on it automatically.

## Connect a GPS receiver

1. Install the **TinyGPSPlus** Arduino library and set
   `TIME_LOCATION_SOURCE GPS` in `Config.h`.
2. Set `SERIAL_GPS` to a free hardware port and `SERIAL_GPS_BAUD` to the
   receiver's NMEA baud rate, normally 9600.
3. Connect receiver TX to controller RX and connect grounds. On ESP32, define
   both `SERIAL_GPS_RX` and `SERIAL_GPS_TX` in `Extended.config.h` if custom
   pin routing is required.
4. Give the receiver a clear view of the sky and enable NMEA date, time, and
   position output. Rebuild, upload, and allow time to obtain a valid fix and
   complete the default two-minute stabilization wait.
5. Check the displayed clock and `TIME_ZONE`. GPS supplies UTC.

Keep that port reserved for GPS after synchronization; OCS uses it again for
later acquisition. Retry timing and acquisition limits are in the
[clock reference](../reference/controller-services.md#clock-validation-and-acquisition).

## Connect an encoder bridge

Select `AXISn_ENCODER SERIAL_BRIDGE` for the fitted dome axis and choose a
dedicated hardware port with `SERIAL_ENCODER`. Set `SERIAL_ENCODER_BAUD` in
`Extended.config.h` to match the bridge; its default is 460800.

Confirm valid encoder counts, scale, and direction before increasing servo
power. Missing or invalid replies are encoder faults. Continue with
[Servo setup](servo.md).

## If communication fails

| Problem | Check first |
| --- | --- |
| No command reply | Correct port and baud, crossed RX/TX where needed, ground, and command framing. |
| Replies contain unrelated text | Another role or debug output sharing the same port. |
| GPS never sets the clock | NMEA output, receiver baud, RX wiring, sky view, and acquisition wait. |
| A bridge reports encoder faults | Dedicated port, baud, valid replies, and bridge power. |
| A port works on one board only | Pinmap assignment and the core's available UART/USB ports. |

For custom configurations, see [Created UART objects](../reference/transports.md#created-hardware-serial-objects)
and [Software serial/feedback latency](../reference/transports.md#software-serial-and-feedback-latency).

[Documentation home](../README.md)
