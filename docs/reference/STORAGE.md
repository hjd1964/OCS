# Storage Backends and Commit Timing

Backups, upgrade/reset procedures, and what survives restart are covered in
[Saved settings](../NV_NOTES.md). This page covers backend selection and
flash-commit behavior.

## Backend overrides

An explicit `NV_DRIVER` (including `OFF`) takes priority. With `NV_DEFAULT`,
storage is selected after the pinmap: fitted board EEPROM, then platform
EEPROM/emulation, then the ZS-042 AT24C32 fallback (4 KiB at `0x57`). Each board
pinmap notes its intended default. See the
[shared selector](../../src/lib/nv/NvSelect.h).

Non-Mbed Arduino-Pico
builds use `NV_PICO` and the core's bundled `EEPROM.h`; Mbed builds retain the
external AT24C32 default. Switching drivers does not migrate saved data between
backends. The new store initializes from configured defaults.

## Delayed and immediate commits

Writes are buffered in RAM. `NV_SHIM_DELAYED` enables the delayed-commit service,
with `NV_WAIT_MS` defaulting to 5000 ms. A changed Pico buffer is committed by
erasing/programming a flash sector; the core skips a write when the buffer
has not changed.

Flash commits pause execution and must be accounted for during timing-critical
motion. Hardware timers do not remove the interrupt blackout. The raw backend's
`commit()` is an immediate barrier, so an extension calling it directly must
account for that pause rather than assuming a delayed write.

[Advanced topics](README.md) | [Setup guides](../README.md)
