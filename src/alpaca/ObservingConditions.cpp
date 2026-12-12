// -----------------------------------------------------------------------------------
// Alpaca Observing Conditions

#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON && defined(WEATHER_PRESENT)

#include <ArduinoJson.h>
#include "Alpaca.h"
#include "../observatory/weather/Weather.h"
#include "../lib/environment/Environment.h"
using onstep::environment::Metric;
using onstep::environment::Slot;
using onstep::environment::environment;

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
  if (WEATHER_CLOUD_CVR != ON || !environment.has(Slot::Outdoor, Metric::SkyTemperature) || !environment.has(Slot::Outdoor, Metric::Temperature)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = weather.cloudCover();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Cloud cover reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsDewPoint() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!environment.has(Slot::Outdoor, Metric::Temperature) || !environment.has(Slot::Outdoor, Metric::Humidity)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float temperature = environment.getTemperature();
  float humidity = environment.getHumidity();
  if (isnan(temperature) || isnan(humidity)) { alpacaJsonFinish(DriverException, "Dew point reading unavailable"); return; }
  alpacaJsonDoc["Value"] = temperature - (100.0 - humidity)/5.0;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsHumidity() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!environment.has(Slot::Outdoor, Metric::Humidity)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getHumidity();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Humidity reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsPressure() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!environment.has(Slot::Outdoor, Metric::Pressure)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getPressure();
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
  if (!environment.has(Slot::Outdoor, Metric::SkyQuality)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getSkyQuality();
  if (isnan(value)) { alpacaJsonFinish(DriverException, "Sky quality reading unavailable"); return; }
  alpacaJsonDoc["Value"] = value;
  alpacaJsonFinish(NoException, "");
}

void alpacaObservingConditionsSkyTemperature() {
  if (!alpacaJsonStart()) return;
  if (!observingConditionsConnection.isConnected()) { alpacaJsonFinish(NotConnectedException, NotConnectedMessage); return; }
  if (!environment.has(Slot::Outdoor, Metric::SkyTemperature)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getSkyTemperature();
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
  if (!environment.has(Slot::Outdoor, Metric::Temperature)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getTemperature();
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
  if (!environment.has(Slot::Outdoor, Metric::WindSpeed)) { alpacaJsonFinish(NotImplementedException, NotImplementedMessage); return; }
  float value = environment.getWindSpeed();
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
    if (WEATHER_CLOUD_CVR == ON && environment.has(Slot::Outdoor, Metric::SkyTemperature) && environment.has(Slot::Outdoor, Metric::Temperature)) {
      char temp[128] = "";
      sstrcpy(temp, environment.sourceName(Slot::Outdoor, Metric::SkyTemperature));
      strcat(temp, " & ");
      strcat(temp, environment.sourceName(Slot::Outdoor, Metric::Temperature));
      alpacaJsonDoc["Value"] = temp;
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("dewpoint")) {
    if (environment.has(Slot::Outdoor, Metric::Temperature) && environment.has(Slot::Outdoor, Metric::Humidity)) {
      char temp[128] = "";
      sstrcpy(temp, environment.sourceName(Slot::Outdoor, Metric::Temperature));
      strcat(temp, " & ");
      strcat(temp, environment.sourceName(Slot::Outdoor, Metric::Humidity));
      alpacaJsonDoc["Value"] = temp;
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("humidity")) {
    if (environment.has(Slot::Outdoor, Metric::Humidity)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::Humidity);
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("pressure")) {
    if (environment.has(Slot::Outdoor, Metric::Pressure)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::Pressure);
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
    if (environment.has(Slot::Outdoor, Metric::SkyQuality)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::SkyQuality);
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
    if (environment.has(Slot::Outdoor, Metric::SkyTemperature)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::SkyTemperature);
      alpacaJsonFinish(NoException, "");
    } else {
      alpacaJsonDoc["Value"] = "";
      alpacaJsonFinish(NotImplementedException, NotImplementedMessage);
    }
  } else

  if (sensorName.equals("temperature")) {
    if (environment.has(Slot::Outdoor, Metric::Temperature)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::Temperature);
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
    if (environment.has(Slot::Outdoor, Metric::WindSpeed)) {
      alpacaJsonDoc["Value"] = environment.sourceName(Slot::Outdoor, Metric::WindSpeed);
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
    age = environment.age(Slot::Outdoor, millis());
  } else
  if (sensorName.equals("cloudcover")) {
    supported = WEATHER_CLOUD_CVR == ON && environment.has(Slot::Outdoor, Metric::SkyTemperature) && environment.has(Slot::Outdoor, Metric::Temperature);
    float skyAge = environment.age(Slot::Outdoor, Metric::SkyTemperature, millis());
    float ambientAge = environment.age(Slot::Outdoor, Metric::Temperature, millis());
    if (skyAge >= 0.0F && ambientAge >= 0.0F) age = max(skyAge, ambientAge);
  } else
  if (sensorName.equals("dewpoint")) {
    supported = environment.has(Slot::Outdoor, Metric::Temperature) && environment.has(Slot::Outdoor, Metric::Humidity);
    float temperatureAge = environment.age(Slot::Outdoor, Metric::Temperature, millis());
    float humidityAge = environment.age(Slot::Outdoor, Metric::Humidity, millis());
    if (temperatureAge >= 0.0F && humidityAge >= 0.0F) age = max(temperatureAge, humidityAge);
  } else
  if (sensorName.equals("humidity")) {
    supported = environment.has(Slot::Outdoor, Metric::Humidity);
    age = environment.age(Slot::Outdoor, Metric::Humidity, millis());
  } else
  if (sensorName.equals("pressure")) {
    supported = environment.has(Slot::Outdoor, Metric::Pressure);
    age = environment.age(Slot::Outdoor, Metric::Pressure, millis());
  } else
  if (sensorName.equals("skyquality")) {
    supported = environment.has(Slot::Outdoor, Metric::SkyQuality);
    age = environment.age(Slot::Outdoor, Metric::SkyQuality, millis());
  } else
  if (sensorName.equals("skytemperature")) {
    supported = environment.has(Slot::Outdoor, Metric::SkyTemperature);
    age = environment.age(Slot::Outdoor, Metric::SkyTemperature, millis());
  } else
  if (sensorName.equals("temperature")) {
    supported = environment.has(Slot::Outdoor, Metric::Temperature);
    age = environment.age(Slot::Outdoor, Metric::Temperature, millis());
  } else
  if (sensorName.equals("windspeed")) {
    supported = environment.has(Slot::Outdoor, Metric::WindSpeed);
    age = environment.age(Slot::Outdoor, Metric::WindSpeed, millis());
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
