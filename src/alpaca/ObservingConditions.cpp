// -----------------------------------------------------------------------------------
// Alpaca Observing Conditions

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON && defined(WEATHER_PRESENT)

#include <ArduinoJson.h>
#include "Alpaca.h"
#include "../observatory/weather/Weather.h"
#include "../libApp/weatherSensor/WeatherSensor.h"

extern JsonDocument alpacaJsonDoc;
AlpacaConnection observingConditionsConnection;

void alpacaObservingConditionsConnected() {
  observingConditionsConnection.handleConnected();
}

void alpacaObservingConditionsAveragePeriod() {
  if (!alpacaJsonStart(HTTP_GET, HTTP_PUT)) return;
  String v = alpacaArgLowerCase("averageperiod");
  if (apc.method() == HTTP_PUT) {
    double averagePeriod;
    if (!convert.atof2(v.c_str(), &averagePeriod) || abs(averagePeriod) > 0.0000001) { alpacaJsonFinish(InvalidValueException, "Invalid value, use 0.0 for instantaneous"); return; }
  } else {
    alpacaJsonDoc["Value"] = 0.0; // no additional averaging
  }
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsCloudCover() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (WEATHER_CLOUD_CVR != ON || !weatherSensor.hasSkyTemperature() || !weatherSensor.hasTemperature()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weather.cloudCover();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Cloud cover reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsDewPoint() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasTemperature() || !weatherSensor.hasHumidity()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float temperature = weatherSensor.temperature();
  float humidity = weatherSensor.humidity();
  if (isnan(temperature) || isnan(humidity)) { alpacaJsonFinish(DriverException, "Dew point reading unavailable"); return; }
  alpacaJsonDoc["Value"] = temperature - (100.0 - humidity)/5.0;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsHumidity() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasHumidity()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.humidity();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Humidity reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsPressure() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasPressure()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.pressure();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Pressure reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsRainRate() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsSkyBrightness() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsSkyQuality() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasSkyQuality()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.skyQuality();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Sky quality reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsSkyTemperature() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasSkyTemperature()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.skyTemperature();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Sky temperature reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsStarFwhm() {
  if (!alpacaJsonStart()) return;
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsTemperature() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasTemperature()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.temperature();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Temperature reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsWindDirection() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsWindGust() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsWindSpeed() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!weatherSensor.hasWindspeed()) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weatherSensor.windspeed();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Wind speed reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value/3.6;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsRefresh() {
  if (!alpacaJsonStart(HTTP_PUT)) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
}

void alpacaObservingConditionsSensorDescription() {
  if (!alpacaJsonStart()) return;

  String sensorName = alpacaArgLowerCase("sensorname");
  if (sensorName.equals("cloudcover")) {
    if (WEATHER_CLOUD_CVR == ON && weatherSensor.hasSkyTemperature() && weatherSensor.hasTemperature()) {
      char temp[128] = "";
      sstrcpy(temp, weatherSensor.skyTemperatureName());
      strcat(temp, " & ");
      strcat(temp, weatherSensor.temperatureName());
      alpacaJsonDoc["Value"] = temp;
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("dewpoint")) {
    if (weatherSensor.hasTemperature() && weatherSensor.hasHumidity()) {
      char temp[128] = "";
      sstrcpy(temp, weatherSensor.temperatureName());
      strcat(temp, " & ");
      strcat(temp, weatherSensor.humidityName());
      alpacaJsonDoc["Value"] = temp;
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("humidity")) {
    if (weatherSensor.hasHumidity()) {
      alpacaJsonDoc["Value"] = weatherSensor.humidityName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("pressure")) {
    if (weatherSensor.hasPressure()) {
      alpacaJsonDoc["Value"] = weatherSensor.pressureName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("rainrate")) {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
  } else

  if (sensorName.equals("skybrightness")) {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
  } else

  if (sensorName.equals("skyquality")) {
    if (weatherSensor.hasSkyQuality()) {
      alpacaJsonDoc["Value"] = weatherSensor.skyQualityName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("starfwhm")) {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
  } else

  if (sensorName.equals("skytemperature")) {
    if (weatherSensor.hasSkyTemperature()) {
      alpacaJsonDoc["Value"] = weatherSensor.skyTemperatureName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("temperature")) {
    if (weatherSensor.hasTemperature()) {
      alpacaJsonDoc["Value"] = weatherSensor.temperatureName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("winddirection")) {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
  } else

  if (sensorName.equals("windgust")) {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
  } else

  if (sensorName.equals("windspeed")) {
    if (weatherSensor.hasWindspeed()) {
      alpacaJsonDoc["Value"] = weatherSensor.windspeedName();
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else
  
  {
    alpacaJsonDoc["Value"] = "";
    alpacaJsonFinish(InvalidValueException, InvalidValueMessage);
  }
}

void alpacaObservingConditionsTimeSinceLastUpdate() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }

  String sensorName = alpacaArgLowerCase("sensorname");
  bool supported = false;
  float age = -1.0F;

  if (sensorName.length() == 0) {
    supported = true;
    age = weatherSensor.age();
  } else
  if (sensorName.equals("cloudcover")) {
    supported = WEATHER_CLOUD_CVR == ON && weatherSensor.hasSkyTemperature() && weatherSensor.hasTemperature();
    float skyAge = weatherSensor.age(WM_SKY_TEMPERATURE);
    float ambientAge = weatherSensor.age(WM_TEMPERATURE);
    if (skyAge >= 0.0F && ambientAge >= 0.0F) age = max(skyAge, ambientAge);
  } else
  if (sensorName.equals("dewpoint")) {
    supported = weatherSensor.hasTemperature() && weatherSensor.hasHumidity();
    float temperatureAge = weatherSensor.age(WM_TEMPERATURE);
    float humidityAge = weatherSensor.age(WM_HUMIDITY);
    if (temperatureAge >= 0.0F && humidityAge >= 0.0F) age = max(temperatureAge, humidityAge);
  } else
  if (sensorName.equals("humidity")) {
    supported = weatherSensor.hasHumidity();
    age = weatherSensor.age(WM_HUMIDITY);
  } else
  if (sensorName.equals("pressure")) {
    supported = weatherSensor.hasPressure();
    age = weatherSensor.age(WM_PRESSURE);
  } else
  if (sensorName.equals("skyquality")) {
    supported = weatherSensor.hasSkyQuality();
    age = weatherSensor.age(WM_SKY_QUALITY);
  } else
  if (sensorName.equals("skytemperature")) {
    supported = weatherSensor.hasSkyTemperature();
    age = weatherSensor.age(WM_SKY_TEMPERATURE);
  } else
  if (sensorName.equals("temperature")) {
    supported = weatherSensor.hasTemperature();
    age = weatherSensor.age(WM_TEMPERATURE);
  } else
  if (sensorName.equals("windspeed")) {
    supported = weatherSensor.hasWindspeed();
    age = weatherSensor.age(WM_WIND_SPEED);
  } else
  if (!sensorName.equals("rainrate") && !sensorName.equals("skybrightness") &&
      !sensorName.equals("starfwhm") && !sensorName.equals("winddirection") && !sensorName.equals("windgust")) {
    alpacaJsonFinish(InvalidValueException, "SensorName, Invalid value");
    return;
  }

  if (!supported) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  alpacaJsonDoc["Value"] = age;
  alpacaJsonFinish(NoException, "");
}

#endif
