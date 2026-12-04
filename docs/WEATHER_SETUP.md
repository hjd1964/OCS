# Weather Sensors and Observing Conditions

OCS displays outside conditions and can use rain, wind, cloud cover, and mains
availability to decide whether conditions are safe. Configure the **Weather
Panel** and **Weather Sensors** sections of [Config.h](../Config.h).

## Enable measurements and select sensors

Set `WEATHER ON` to display the panel. Enable each measurement you want, then
select a sensor that supplies it. For example, a BME280 at address `0x76`:

```cpp
#define WEATHER ON
#define WEATHER_TEMPERATURE ON
#define WEATHER_PRESSURE ON
#define WEATHER_HUMIDITY ON
#define WEATHER_SENSOR_TPH_BME280 0x76
```

Use the address fitted to your module, commonly `0x76` or `0x77` for this
sensor. Leave unused sensor choices `OFF`. Configure one source per reading
unless deliberately combining sensors; enabling several temperature sensors
does not average them together or provide an automatic backup.

If a reading is unavailable, check the sensor connection and allow time for a valid sample. Details for software clients are in the [weather API reference](reference/EQUIPMENT.md#weather-readings-through-alpaca).

`WEATHER_SENSOR_TIMEOUT` sets how many seconds a reading may go without a valid
sample before it becomes unavailable (NaN). The default is 120 seconds; choose
1-3600 seconds and allow longer than the normal sensor polling interval.
This applies to all weather readings, including rain, with or without Alpaca.
Weather safety checks treat expired wind, rain, or cloud readings as unsafe.
A new valid sample automatically restores the reading.

| Sensor setting | What it measures | Configuration value |
| --- | --- | --- |
| `WEATHER_SENSOR_TPH_BME280` | Outside temperature, pressure, humidity. | I2C address `0x76` or `0x77`. |
| `WEATHER_SENSOR_TP_BMP280` | Temperature and pressure. | I2C address `0x76` or `0x77`. |
| `WEATHER_SENSOR_TP_BMP085` | BMP085/BMP180 temperature and pressure. | I2C address `0x77`. |
| `WEATHER_SENSOR_TH_DHT` | DHT temperature and humidity. | Sense channel 1-8; also choose `WEATHER_SENSOR_TH_DHT_TYPE`: `DHT11`, `DHT21`, or `DHT22`. |
| `WEATHER_SENSOR_TH_SI7021` | Temperature and humidity. | Enable the supported I2C sensor at `0x40`. |
| `WEATHER_SENSOR_T_ANALOG` | Analog temperature sensor. | Analog channel 1-16 and `WEATHER_SENSOR_T_ANALOG2DEGC(x)` conversion. |
| `WEATHER_SENSOR_WIND_CUP` | Cup-anemometer wind speed. | Sense channel 1-8 and the pulse-to-speed conversion described below. |
| `WEATHER_SENSOR_WIND_REV_P` | Modern Device Rev P wind sensor. | Analog channel 1-16. |
| `WEATHER_SENSOR_RAIN_GENERIC` | Analog rain detector. | Analog channel 1-16 and wet/dry thresholds. |
| `WEATHER_SENSOR_RAIN_DIGITAL` | Rain detector with switched output. | Sense channel 1-8. |
| `WEATHER_SENSOR_CLOUD_MLX90614` | Infrared sky temperature for cloud estimation. | Sensor I2C address, normally `0x5A`. |
| `WEATHER_SENSOR_SKYQ_TSL2591` | Sky brightness estimate. | Set `0x28` as listed in `Config.h`; requires the OCS-compatible TSL2591 library. |

Indoor thermostat sensors have separate settings. If indoor and outdoor I2C
sensors share a bus, they need distinct supported addresses.

Connect I2C sensors to the controller's selected bus (`HAL_WIRE`): by default,
`Wire1` on Teensy 3.5/3.6 and `Wire` on other controllers. The TSL2591 is an
exception and always uses `Wire`. When upgrading a Teensy 3.5/3.6 installation,
check that the other I2C sensors are connected to the selected bus.

For DHT sensors, choose a Sense input that exists on your controller.
An unavailable input prevents that sensor from starting.

## Temperature, humidity, and pressure

Enable `WEATHER_TEMPERATURE`, `WEATHER_HUMIDITY`, and/or `WEATHER_PRESSURE` for
the available readings. Temperature is measured in degrees C, humidity in
percent, and pressure in mbar. Display units can be changed with
`DISPLAY_LANGUAGE`; command units are listed in [Commands](reference/COMMAND_REFERENCE.md).

Set `WEATHER_ALTITUDE` to your site's altitude in metres for pressure
compensation where used. `WEATHER_NOMINAL_PRESSURE` sets the pressure chart's
reference. The `:Gb#` command reports absolute pressure, not sea-level pressure.
Temperature, humidity, and pressure readings do not themselves trigger the
weather unsafe condition.

## Wind

Enable `WEATHER_WIND_SPD` and choose either the cup or Rev P sensor.

For a cup anemometer, set `WEATHER_SENSOR_WIND_CUP2KPH(x)` from your instrument's
calibration. Here `x` is pulses per minute, not revolutions per minute unless
your sensor gives exactly one pulse per revolution. `WEATHER_SENSOR_WIND_EDGE`
selects `RISING` or `FALLING`; `WEATHER_SENSOR_WIND_CUP_DB` optionally rejects
closely spaced pulses to reduce contact bounce.

Known limitation: with `WEATHER_SENSOR_WIND_CUP_DB` enabled, a gap of more than
24.9 days without an accepted pulse can cause returning wind pulses to be
ignored and wind speed to remain zero. Restart the controller to restore
pulse counting. Leaving debounce `OFF` (the default) avoids this limitation.

Choose a Sense input that exists on your controller and supports interrupts.
An unavailable or unsupported input leaves wind speed invalid.

`WEATHER_WIND_SPD_THRESHOLD` is in km/h regardless of website display units.
Wind above it, or an invalid wind reading, is unsafe. `WEATHER_WIND_ACCUMULATE`
can keep conditions unsafe after a gust while wind settles; it is not a
simple fixed number of seconds.

Wind accumulation and recovery update once per second, independently of how
often the website or connected clients request safety status.

Check `:Gw#` for wind speed and `:GW#` for `OK#`, `HIGH#`, or platform NaN
text followed by `#` when the reading is invalid.

## Rain

Enable `WEATHER_RAIN` and select one rain detector.

- For a digital detector, its assigned Sense input must exist, be enabled,
  and be ON when wet. An unavailable input leaves the rain reading invalid.
- For an analog detector, readings at or below `WEATHER_SENSOR_RAIN_LOW` mean
  wet; readings above `WEATHER_SENSOR_RAIN_HIGH` mean dry. The band between
  them is a warning state. Thresholds are fractions from 0.0 to 1.0.

`:GR#` returns `1#` wet, `2#` warning, or `3#` dry. Wet and invalid readings
are unsafe; the intermediate warning state is not itself classified unsafe.
Check the displayed result with the detector dry and with it activated.

## Clouds

Enable `WEATHER_CLOUD_CVR` and select the MLX90614. Cloud estimation needs both
sky infrared temperature and a valid outside-air temperature, so also provide
an ambient-temperature sensor.

With cloud monitoring disabled, Alpaca reports cloud cover as unavailable.

OCS compares sky temperature minus outside-air temperature. A clear sky
typically gives a more negative difference; cloud brings the sky reading
closer to ambient. The averaged difference is compared with
`WEATHER_SAFE_THRESHOLD`. For example, with a threshold of `-14`, a reading
of `-10` is unsafe and `-20` is below the unsafe threshold.

The `WEATHER_VCLR_THRESHOLD`, `WEATHER_CLER_THRESHOLD`, `WEATHER_HAZE_THRESHOLD`,
`WEATHER_OVRC_THRESHOLD`, `WEATHER_CLDY_THRESHOLD`, and `WEATHER_VCLD_THRESHOLD`
settings divide the displayed cloud descriptions. Tune them from observations
at your site; they do not replace `WEATHER_SAFE_THRESHOLD`.

Aim the infrared sensor at the sky and compare readings under known clear
and cloudy conditions. `:G2#` reads sky temperature, `:G3#` reads the averaged
difference, and `:GC#` reads the cloud description. The averaging means the
cloud indication changes gradually.

## Sky quality and charts

Enable `WEATHER_SKY_QUAL` with the TSL2591 to estimate sky brightness in
magnitudes per square arcsecond. Higher values mean a darker sky. It is a
brightness estimate, not a separate automatic-closing trigger. `:GQ#` reads it.

Set `WEATHER_CHARTS ON` for logging and charts. SD-based controllers need the
chart file and card preparation described beside this option in `Config.h`.
ESP32 uses its internal filesystem. If readings work but charts do not, check
the chart resource and storage setup.

## Verify before enabling automatic closing

After uploading, allow sensors time to produce readings; several update at
roughly 30-second intervals. Check sensor names and values, including the
rain and wind responses. `NaN` means no usable reading, not a safe condition.

`:Gs#` reads the combined safety status. To act on it, configure
`ROOF_AUTOCLOSE_SAFETY ON` as described in [Roof control](ROOF_SETUP.md).
Displaying weather alone does not enable automatic roof closing.

[All setup guides](README.md)
