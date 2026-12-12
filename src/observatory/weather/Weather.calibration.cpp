// OCS owns the saved calibration; the environment library owns acquisition.
#include "Weather.h"

#ifdef WEATHER_PRESENT
#include "../../lib/environment/adapters/outdoor/SkyQTsl2591.h"
#include "../../lib/nv/Nv.h"

#if WEATHER_SENSOR_SKYQ_TSL2591 != OFF
namespace {
constexpr const char *SKY_CALIBRATION_KEY = "SKYQ_TSL_CAL1";
static_assert(sizeof(Tsl2591w::Calibration) == 12, "Sky calibration record layout changed; version its NV key.");

bool saveSkyCalibration(const Tsl2591w::Calibration &calibration) {
  const bool saved = nv().kv().put(SKY_CALIBRATION_KEY, calibration) == KvPartition::Status::Ok;
  if (!saved) { DLF("WRN: Weather, unable to save TSL2591 calibration"); }
  return saved;
}
}
#endif

void Weather::initSkyCalibration() {
  #if WEATHER_SENSOR_SKYQ_TSL2591 != OFF
    if (!tsl2591w.isActive()) return;
    auto saved = tsl2591w.getCalibration();
    const auto status = nv().kv().get(SKY_CALIBRATION_KEY, saved);
    if (status == KvPartition::Status::Ok) {
      if (!tsl2591w.restoreCalibration(saved)) { DLF("WRN: Weather, invalid saved TSL2591 calibration; using defaults"); }
    } else if (status != KvPartition::Status::NotFound) {
      DLF("WRN: Weather, unable to read TSL2591 calibration; using defaults");
    }
    tsl2591w.setCalibrationSaver(saveSkyCalibration);
  #endif
}
#endif
