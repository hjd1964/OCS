# Advanced Serial Port Mapping

Use [Serial connection setup](../setup/connections.md) for wiring, baud rates, and
connecting a computer, mount, GPS, or encoder bridge. This page covers board
mappings and custom transports.

## Board mappings and extra USB ports

| Board / role | Port object and constraints |
| --- | --- |
| OCS3/OCS4 command B | `Serial1`, when command B is enabled. |
| OCS3/OCS4 command C, Teensy 4.1 | `Serial2`, on RX/TX pins 7/8. |
| OCS3/OCS4 command C, Teensy 3.5/3.6 | `Serial3`, on RX/TX pins 7/8. |
| OCS3/OCS4 command D | `SerialUSB1`, when the Teensy USB type exposes it. |

The USB type controls which virtual serial objects exist. OCS wraps command
ports A-D; defining another port in a pinmap does not by itself add a command
server. USB virtual serial does not allocate a GPIO UART.

For a GPS receiver on the OCS3/OCS4 pins 7/8 terminal, use `SERIAL_GPS Serial2`
on Teensy 4.1 or `SERIAL_GPS Serial3` on Teensy 3.5/3.6. Keep command C
disabled (`SERIAL_C_BAUD_DEFAULT OFF`) when GPS uses that terminal.

## Created hardware serial objects

Some shared-library paths recognize `HardSerial` and create a `HardwareSerial`
object using configured RX/TX pins. Constructor support, available UARTs, and
routing depend on the Arduino core; this is not a portable substitute for a
named hardware UART on every board.

ESP32 custom GPS routing uses an available named hardware port and both
`SERIAL_GPS_RX` and `SERIAL_GPS_TX`; the practical steps are in
[GPS setup](../setup/connections.md#connect-a-gps-receiver).

## Software serial and feedback latency

GPS also recognizes `SoftSerial`. Support and blocking behavior vary by core
and library. Test acquisition while normal OCS workloads run before relying
on a software-serial configuration.

For encoder feedback, include transaction time, read cadence, and library
blocking in the control-loop budget. UART baud alone does not establish a
usable encoder sample rate. See [Encoder throughput](../../src/lib/axis/motor/servo/CONFIGURATION.md#budget-encoder-throughput-and-pwm-resolution)
and [sampled velocity estimation](../../src/lib/encoder/VELOCITY.md#identify-where-the-timing-comes-from).

[Documentation home](../README.md)
