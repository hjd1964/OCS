# Status Monitoring

The status panel displays mains availability, supply/battery measurements,
and optional processor information. Configure the **Status Panel Features**
section of [Config.h](../Config.h).

`TIME_DISPLAY STD` shows local standard time using `TIME_ZONE`.
`TIME_DISPLAY UT1` shows universal time without the local timezone offset.
Automatic daylight-saving adjustment is not supported.

## Select the measurements

Set `STAT ON`, then enable the measurements you have connected:

| Setting | Purpose |
| --- | --- |
| `STAT_MAINS_SENSE` | Sense input that is ON when mains power is available. |
| `STAT_MAINS_CURRENT_ANALOG` | Analog channel for mains current. |
| `STAT_MAINS_AUX_CURRENT_ANALOG` | Analog channel for a second mains-current measurement. |
| `STAT_DC_VOLTAGE_ANALOG`, `STAT_DC_CURRENT_ANALOG` | Analog channels for the DC supply. |
| `STAT_BATTERY_VOLTAGE_ANALOG`, `STAT_BATTERY_CURRENT_ANALOG` | Analog channels for the roof battery. |
| `STAT_PROCESSOR_RAM` | Optional free-memory display on supported Mega2560 builds. |

Sense and Analog numbers select numbered board inputs, not raw processor pins.
Voltage/current channels also need their conversion formulas configured.
See [Analog measurements](ANALOG_NOTES.md). The supplied `x*NAN` formulas are
placeholders and will not give useful measurements.

## Mains loss and safety status

`STAT_MAINS_SENSE` should indicate ON with mains present and OFF on a failure.
`STAT_MAINS_SAFETY_DELAY` sets the delay before mains loss is considered unsafe.
Safety status updates once per second; refreshing the website or querying
status more often does not shorten this delay.
Voltage and current display channels do not define shutdown thresholds.

With `ASCOM_ALPACA_SERVER ON`, mains sensing also provides an Alpaca
SafetyMonitor device, even when no weather measurements are enabled.

Automatic roof closure is selected separately with `ROOF_AUTOCLOSE_SAFETY`.
See [Roof control](ROOF_SETUP.md) for setup and current automatic-closing
limitations.

## Check operation

Compare voltage/current readings with a known measurement. Check that the
mains indication follows the mains-monitor input. `:GP#` reports `OK#`,
`OUT#`, or `N/A#` if mains sensing is not configured; `:Gs#` reports combined
observatory safety status.

[All setup guides](README.md)
