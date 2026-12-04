# Thermostat and Humidity Control

OCS can switch heating, cooling/ventilation, and a dehumidifier using an indoor
sensor. Configure the **Thermostat Panel** and **Thermostat Sensors** sections
of [Config.h](../Config.h).

## Assign the outputs and indoor sensor

Set `THERMOSTAT ON`, then assign the relay channels used by `HEAT_RELAY`,
`COOL_RELAY`, and `HUMIDITY_RELAY`. Leave unused outputs `OFF`.
`THERMOSTAT_HUMIDITY ON` displays indoor humidity.

| Sensor setting | Readings | Value |
| --- | --- | --- |
| `THERMOSTAT_SENSOR_TPH_BME280` | Temperature and humidity, plus pressure. | I2C address `0x76` or `0x77`. |
| `THERMOSTAT_SENSOR_TP_BMP280` | Temperature, plus pressure. | I2C address `0x76` or `0x77`. |
| `THERMOSTAT_SENSOR_TP_BMP085` | BMP085/BMP180 temperature, plus pressure. | I2C address `0x77`. |
| `THERMOSTAT_SENSOR_TH_DHT` | Temperature and humidity. | Sense channel 1-8; also set `THERMOSTAT_SENSOR_TH_DHT_TYPE`. |
| `THERMOSTAT_SENSOR_TH_SI7021` | Temperature and humidity. | Enable the supported I2C sensor at `0x40`. |
| `THERMOSTAT_SENSOR_T_ANALOG` | Temperature only. | Analog channel 1-16 and `THERMOSTAT_SENSOR_T_ANALOG2DEGC(x)`. |

A temperature-only sensor cannot supply dehumidifier control. Indoor and
outside weather sensors are selected separately; give devices sharing an
I2C bus different supported addresses.

Connect indoor I2C sensors to the controller's selected bus (`HAL_WIRE`):
by default, `Wire1` on Teensy 3.5/3.6 and `Wire` on other controllers.
When upgrading a Teensy 3.5/3.6 installation, check the sensor's bus connection.

For DHT sensors, choose a Sense input that exists on your controller.
An unavailable input prevents that sensor from starting.

For example, heating on relay 4 with an indoor BME280 at `0x77`:

```cpp
#define THERMOSTAT ON
#define HEAT_RELAY 4
#define THERMOSTAT_SENSOR_TPH_BME280 0x77
```

## Choose operating setpoints

Set the operating values in the website's number fields, using the units shown
beside each field. Finish editing a field to apply the change. Settings are
remembered after restart; enter zero to turn a control off immediately.

| Control | What to choose |
| --- | --- |
| Heating | The temperature below which heating should run. |
| Cooling/ventilation | The temperature above which cooling should run. |
| Dehumidifying | The humidity above which the dehumidifier should run. |

Keep the heating setpoint below the cooling setpoint. Temperature settings
cover 0-40 degrees C (32-104 degrees F), with zero reserved for OFF in either
display mode. Humidity accepts 0-80%, with zero for OFF. Invalid entries keep
the previous setting. The website displays whole-degree/whole-percent values;
[precision and command details](reference/EQUIPMENT.md#thermostat-setpoint-precision)
are in the technical reference.

Dehumidifying turns on above its setpoint and stays on until humidity falls
more than five percentage points below it. With a 60% setpoint, it turns on
above 60% and off below 55%; within that band it keeps its current state.

The controls are checked about every five minutes. Other setpoint changes
take effect at the next check. Temperature control uses averaged readings.
Invalid or expired temperature or humidity readings cause the corresponding
output to turn off at its next control check.

`THERMOSTAT_SENSOR_TIMEOUT` sets how many seconds an indoor reading may go
without a valid sample before it becomes unavailable (NaN). The default is
120 seconds; choose 1-3600 seconds and allow longer than the normal sensor
polling interval. Temperature, humidity, and pressure expire independently.
A new valid sample restores the reading automatically; heating, cooling, and
dehumidifying respond at the next control check.

## Operation with the roof open

`HEAT_WITH_ROOF_OPEN`, `COOL_WITH_ROOF_OPEN`, and `HUMIDITY_WITH_ROOF_OPEN`
allow their respective controls to run with the roof open. When the roof
panel is enabled and these options are `OFF`, the roof must indicate closed.
A missing or incorrect closed-limit indication can therefore keep a control off.

## Check operation

Read `:GT#` or the website's indoor readings and compare with a known value.
Use `:GH#`, `:GV#`, and `:GD#` to check saved setpoints. Verify output channel
assignments and allow for the five-minute control interval when checking a
setpoint change. After a storage reset, restore the desired setpoints; they
start at zero. See [Saved settings](NV_NOTES.md).

[All setup guides](README.md)
