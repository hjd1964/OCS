# Weather Sensors and Observing Conditions

OCS displays outside conditions and can use rain, wind, cloud cover, and mains
availability to decide whether conditions are safe. Configure the **Weather
Panel** and **Weather Sensors** sections of [Config.h](../../Config.h).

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

If a reading is unavailable, check the sensor connection and allow time for a valid sample. Details for software clients are in the [weather API reference](../reference/equipment-api.md#weather-readings-through-alpaca).

`WEATHER_SENSOR_TIMEOUT` sets how many seconds a reading may go without a valid
sample before it becomes unavailable (NaN). The default is 120 seconds; choose
0-3600 seconds (zero disables expiry) and allow longer than the normal sensor polling interval.
This applies to all weather readings, including rain, with or without Alpaca.
Weather safety checks treat expired wind, rain, or cloud readings as unsafe.
A new valid sample automatically restores the reading.

| Sensor setting | What it measures | Configuration value |
| --- | --- | --- |
| `WEATHER_SENSOR_TPH_BME280` | Outside temperature, pressure, humidity. | I2C address `0x76` or `0x77`. |
| `WEATHER_SENSOR_TP_BMP280` | Temperature and pressure. | I2C address `0x76` or `0x77`. |
| `WEATHER_SENSOR_TP_BMP085` | BMP085/BMP180 temperature and pressure. | I2C address `0x77`. |
| `WEATHER_SENSOR_TH_DHT` | DHT temperature and humidity. | Sense channel 1-8; also choose `WEATHER_SENSOR_TH_DHT_TYPE`: `DHT11`, `DHT21`, or `DHT22`. |
| `WEATHER_SENSOR_TH_SI7021` | Si7021/HTU21D temperature and humidity. | Native driver at fixed I2C address `0x40`. |
| `WEATHER_SENSOR_T_ANALOG` | Analog temperature sensor. | Analog channel 1-16 and `WEATHER_SENSOR_T_ANALOG2DEGC(x)` conversion. |
| `WEATHER_SENSOR_WIND_CUP` | Cup-anemometer wind speed. | Sense channel 1-8 and the pulse-to-speed conversion described below. |
| `WEATHER_SENSOR_WIND_REV_P` | Modern Device Rev P wind sensor. | Analog channel 1-16. |
| `WEATHER_SENSOR_RAIN_GENERIC` | Analog rain detector. | Analog channel 1-16 and wet/dry thresholds. |
| `WEATHER_SENSOR_RAIN_DIGITAL` | Rain detector with switched output. | Sense channel 1-8. |
| `WEATHER_SENSOR_CLOUD_MLX90614` | Infrared sky temperature for cloud estimation. | Native SMBus driver; sensor address normally `0x5A`. |
| `WEATHER_SENSOR_SKYQ_TSL2591` | Sky brightness estimate. | Native driver at `0x29`; legacy `0x28` configuration is also accepted. |

Indoor thermostat sensors have separate settings. If indoor and outdoor I2C
sensors share a bus, they need distinct supported addresses.

BME280 support is built in for both weather and thermostat. It does not require
the Adafruit BME280 library; see the [shared driver](../../src/lib/environment/bme280/README.md).
BMP280 also uses a [built-in shared driver](../../src/lib/environment/bmp280/README.md)
and no longer requires the Adafruit BMP280 library. Both sensors sleep between
forced measurements to limit self-heating.

BMP085/BMP180 now also uses a [built-in driver](../../src/lib/environment/bmp085/README.md),
with single-shot conversions and standby between polls. The Adafruit BMP085
library is no longer required.

Si7021/HTU21D now uses a [built-in driver](../../src/lib/environment/si7021/README.md)
with CRC checks, heater disabled and short callbacks between conversions.
The Adafruit Si7021 and HTU21DF libraries are no longer required. Two such sensors
need separate buses because both have fixed address `0x40`; use the per-slot
`WEATHER_SENSOR_TH_SI7021_WIRE` and `THERMOSTAT_SENSOR_TH_SI7021_WIRE` settings.

Weather readings occupy the environment library's outdoor slot; thermostat
readings occupy its independent indoor slot. Each metric retains its own
last-valid timestamp, and a failed read does not make that timestamp newer.
The same expiry applies to values supplied with `environment.setTemperature()`
and the other setters when no physical sensor owns that metric.

Connect I2C sensors to the controller's selected bus (`HAL_WIRE`): by default,
`Wire1` on Teensy 3.5/3.6 and `Wire` on other controllers. This includes the
TSL2591. When upgrading a Teensy 3.5/3.6 installation, check that all I2C sensors
are connected to the selected bus.

For DHT sensors, choose a Sense input that exists on your controller.
An unavailable input prevents that sensor from starting.
DHT11, DHT21 and DHT22 use a [built-in driver](../../src/lib/environment/dht/README.md);
the external DHT library is no longer needed. Allow two seconds after startup
before the first reading. Two physical DHT sensors need separate Sense inputs.
Reception uses edge interrupts where available, with a polling fallback bounded
to 10 ms on other pins; global interrupts remain enabled.

## Temperature, humidity, and pressure

Enable `WEATHER_TEMPERATURE`, `WEATHER_HUMIDITY`, and/or `WEATHER_PRESSURE` for
the available readings. Temperature is measured in degrees C, humidity in
percent, and pressure in mbar. Display units can be changed with
`DISPLAY_LANGUAGE`; command units are listed in [Commands](../reference/commands.md).

Set `WEATHER_ALTITUDE` to your site's altitude in metres for pressure
compensation where used. `WEATHER_NOMINAL_PRESSURE` sets the pressure chart's
reference. The `:Gb#` command reports absolute pressure, not sea-level pressure.
Temperature, humidity, and pressure readings do not themselves trigger the
weather unsafe condition.

Analog temperature requires an available `ASENSEn_PIN` and an explicit
`WEATHER_SENSOR_T_ANALOG2DEGC(x)` conversion. Its argument is one normalized
0..1 ADC sample, not volts; use `HAL_VCC` in the conversion when converting that
fraction to voltage across controller types. Invalid input skips the conversion
and reports NaN. Converted temperatures must be finite and within -60..60 C.
The source timestamps the completed ADC read and preserves its last-valid
timestamp on failure. Both ADC rails are accepted if the conversion gives a
valid temperature.

## Wind

Enable `WEATHER_WIND_SPD` and choose either the cup or Rev P sensor.

For a cup anemometer, set `WEATHER_SENSOR_WIND_CUP2KPH(x)` from your instrument's
calibration. Here `x` is pulses per minute, not revolutions per minute unless
your sensor gives exactly one pulse per revolution. `WEATHER_SENSOR_WIND_EDGE`
selects `RISING` or `FALLING`; `WEATHER_SENSOR_WIND_CUP_DB` optionally rejects
closely spaced pulses to reduce contact bounce.
The driver configures `SENSEn_PIN` using `SENSEn_INIT`, defaulting to
`INPUT_PULLUP`, before attaching the interrupt. Use `INPUT` for an externally
driven signal or external pull resistor; unsupported input modes prevent startup.

Debounce defaults to `OFF`. When enabled, its unsigned elapsed-time check
handles long idle periods and timer rollover. The first pulse is accepted;
later pulses at or within the configured debounce interval are ignored.

The priority-7 polling task measures pulses over the actual time since startup
or the previous sample. A poll in the same millisecond retains pulses for the
next measurement window. Zero pulses over a nonzero window reports calm wind.

Choose a Sense input that exists on your controller and supports interrupts.
An unavailable or unsupported input leaves wind speed invalid.

For the Modern Device Rev P, `WEATHER_SENSOR_WIND_REV_P` selects an available
analog channel. The driver retains the existing OCS calibration curve, normalized
to a 10-bit, 5 V reading regardless of controller ADC resolution or voltage.
Valid readings at or below its zero-wind baseline report zero instead of NaN.
Nonfinite, out-of-range and zero/full-scale ADC readings remain unavailable,
as do calculated speeds outside the environment library's 0-250 km/h range.
Failed readings do not refresh the last-valid timestamp. Sampling runs at
priority 7 without an added wait. The separate TMP output is not sampled, so
the driver applies no software temperature correction.

The Rev P is an analog sensor; these checks cannot reliably detect a disconnected
or malfunctioning device that still produces a plausible voltage. Check the
[manufacturer's sensor and calibration information](https://moderndevice.com/products/Wind-Sensor-Rev-P)
when commissioning it.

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
  and be ON when wet. The driver uses `SENSEn_PIN`, `SENSEn_INIT` and
  `SENSEn_ON_STATE` for the selected channel. If only the pin is defined,
  initialization defaults to `INPUT_PULLUP` and wet defaults to `LOW`.
  An unavailable pin, disabled trigger or invalid input settings prevent startup.
- For an analog detector, readings at or below `WEATHER_SENSOR_RAIN_LOW` mean
  wet; readings above `WEATHER_SENSOR_RAIN_HIGH` mean dry. The band between
  them is a warning state. Thresholds are finite fractions satisfying
  `0 <= LOW <= HIGH <= 1`. Equal thresholds give wet/dry operation without a
  warning band. An unavailable analog input or invalid thresholds prevent startup.

The digital detector owns a fixed-storage `SenseInput` and does not depend on
global Sense handle numbering or consume a global Sense slot. This also allows
OnStepX to use a configured `SENSEn_PIN` without registering a channel elsewhere.
Its priority-7 task checks the input every 5 ms to keep polarity/filtering current,
and publishes wet/dry readings at `WEATHER_SENSOR_SAMPLE_PERIOD`; zero disables
sampling. Each published reading carries its acquisition timestamp and expires
normally if updates stop.

Analog rain sampling runs at priority 7 without an added wait. Nonfinite and
out-of-range readings become unavailable without refreshing the last-valid
timestamp. Zero and full-scale readings are valid: zero means wet, full scale
follows the configured thresholds. Each valid result is timestamped after the
analog read and obeys the normal weather expiry setting.

`:GR#` returns `1#` wet, `2#` warning, or `3#` dry. Wet and invalid readings
are unsafe; the intermediate warning state is not itself classified unsafe.
Check the displayed result with the detector dry and with it activated.

## Clouds

Enable `WEATHER_CLOUD_CVR` and select the MLX90614. Cloud estimation needs both
sky infrared temperature and a valid outside-air temperature, so also provide
an ambient-temperature sensor.

The MLX90614 uses the [built-in shared driver](../../src/lib/environment/mlx90614/README.md);
the Adafruit MLX90614 library is no longer required. Reads check SMBus PEC and
the device's error flag. Its transactions use a 10..100 kHz bus clock, temporarily
reducing and restoring a faster configured clock. The sensor remains in
continuous conversion mode. To select another bus, define
`WEATHER_SENSOR_CLOUD_MLX90614_WIRE` (default `HAL_WIRE`).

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

The native TSL2591 driver starts an acquisition every 30 seconds and returns
between integration checks so other tasks can run. It powers down between
acquisitions. With the defaults the value is an instrumental magnitude;
calibrate it before treating it as mag/arcsec^2. OCS saves the two dark offsets
and magnitude zero point in its existing named NV settings store and restores
them at startup.

1. Cover the sensor completely and send `:SQD#`. A reply of `1` means capture
   started; `0` means it could not start. Sixteen dark frames take roughly
   11 seconds without waiting inside the acquisition callbacks.
2. Poll `:GQC#`. It returns `state,samples,dark0,dark1,zeroPoint#`.
   State is `0` idle, `1` running, `2` complete and saved, or `3` failed.
   The state describes this boot's dark capture, so a restored calibration
   starts with state `0`. A failed capture leaves the previous calibration active.
3. Uncover the sensor and allow a new ordinary sky reading (acquisition resumes
   30 seconds after capture finishes). Aim at a clear, moonless zenith sky.
   Use a reference meter, or an online estimate for that site's sky brightness
   as a first-order reference. Send, for example, `:SQ21.5#` to assign
   21.5 mag/arcsec^2 to the latest valid reading. This number is an example,
   not a universal sky value. Reply `1` means accepted and saved; `0` means
   no usable reading, invalid input, or a storage failure.

Calibration writes use the normal background NV writeback. Allow it to finish
before power cycling the controller.

Darkness determines offsets in linear channel counts; it does not represent
zero magnitude. Sky quality is `NaN` during dark capture.
An online estimate limits absolute accuracy, while a meter with comparable
field of view gives a better reference. Full-moon sky away from the Moon is
not a fixed brightness: lunar altitude, angular separation and atmospheric
extinction matter ([moonlight model](https://doi.org/10.1086/132921)).

Optional `WEATHER_SKY_QUAL_ZERO` (default 0) and
`WEATHER_SKY_QUAL_DARK_CH0` / `WEATHER_SKY_QUAL_DARK_CH1` (default 0)
provide fallback values when no valid saved calibration exists. Dark offsets
are normalized to High gain / 100 ms counts. `WEATHER_SKY_QUAL_SCALE`
(default 1, must be positive) stays fixed while calibrating. Saved NV values
take precedence over the fallback offsets and zero point. Previous formula
calibration values need to be measured again; see
`src/lib/environment/tsl2591/README.md` for the model and limitations.
When a valid outdoor temperature is available, approximate per-channel response
curves normalize the ADC readings to 25 C before brightness is estimated.
The curve extends the datasheet with our estimated -10 C point. Temperatures
below -10 C use that endpoint; temperatures above 50 C use the 50 C endpoint.
Missing or expired temperature leaves readings uncorrected. Temperature should
be measured near the TSL2591; this approximate correction still needs hardware checks.
Failed acquisitions invalidate the reading; the configured
weather timeout also expires readings that stop updating.
Setting a sky reference keeps the reading's original timestamp.

Set `WEATHER_CHARTS ON` for logging and charts. SD-based controllers need the
chart file and card preparation described beside this option in `Config.h`.
ESP32 uses its internal filesystem. If readings work but charts do not, check
the chart resource and storage setup.

## Verify before enabling automatic closing

After uploading, allow sensors time to produce readings; several update at
roughly 30-second intervals. Check sensor names and values, including the
rain and wind responses. `NaN` means no usable reading, not a safe condition.

`:Gs#` reads the combined safety status. To act on it, configure
`ROOF_AUTOCLOSE_SAFETY ON` as described in [Roof control](roof.md).
Displaying weather alone does not enable automatic roof closing.

[Documentation home](../README.md)
