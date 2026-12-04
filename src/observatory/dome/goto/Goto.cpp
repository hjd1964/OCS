// Dome Goto control
#include "Goto.h"

#ifdef DOME_PRESENT

#include "../Dome.h"
#include "../../roof/Roof.h"

void Goto::init() {
  setHomeTargets();
}

CommandError Goto::request() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  if (!isAzimuthTargetValid() || !isAltitudeTargetValid()) return CE_SLEW_ERR_OUTSIDE_LIMITS;

  CommandError e = requestAzimuth();
  #if AXIS2_DRIVER_MODEL != OFF
    if (e == CE_NONE) {
      e = requestAltitude();
      if (e != CE_NONE) axis1.autoSlewAbort();
    }
  #endif
  return e;
}

CommandError Goto::requestAzimuth() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  if (!isAzimuthTargetValid()) return CE_SLEW_ERR_OUTSIDE_LIMITS;
  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif
  if (park.state != PS_UNPARKED) return CE_SLEW_ERR_IN_PARK;
  if (home.state == HS_HOMING) return CE_SLEW_IN_MOTION;
  park.restoreBacklash();
  if (park.backlashRestorePending) return CE_SLEW_IN_MOTION;

  VF("MSG: Dome, goto azimuth target coordinate set ("); V(targetAzm); VL("°)");
  VLF("MSG: Dome, starting azimuth goto");

  if (!axis1.isEnabled()) axis1.enable(true);
  axis1.setTargetCoordinate(targetAzm);

  if (axis1.isSlewing()) return CE_NONE;

  CommandError e = axis1.autoGoto(AXIS1_SLEW_RATE_DESIRED);
  return e;
}

CommandError Goto::requestSync() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  if (!isAzimuthTargetValid()) return CE_SLEW_ERR_OUTSIDE_LIMITS;
  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif
  if (park.state != PS_UNPARKED) return CE_SLEW_ERR_IN_PARK;
  if (dome.isSlewing() || home.state == HS_HOMING) return CE_SLEW_IN_MOTION;

  VF("MSG: Dome, sync azimuth target coordinate set ("); V(targetAzm); VL("°)");
  axis1.setInstrumentCoordinate(targetAzm);

  return CE_NONE;
}

CommandError Goto::requestAltitude() {
  #if AXIS2_DRIVER_MODEL != OFF
    if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
    if (!isAltitudeTargetValid()) return CE_SLEW_ERR_OUTSIDE_LIMITS;
    #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
      if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
    #endif
    if (park.state != PS_UNPARKED) return CE_SLEW_ERR_IN_PARK;
    if (home.state == HS_HOMING) return CE_SLEW_IN_MOTION;
    park.restoreBacklash();
    if (park.backlashRestorePending) return CE_SLEW_IN_MOTION;

    VF("MSG: Dome, goto altitude target coordinate set ("); V(targetAlt); VL("°)");
    VLF("MSG: Dome, starting altitude goto");

    if (!axis2.isEnabled()) axis2.enable(true);
    axis2.setTargetCoordinate(targetAlt);

    if (axis2.isSlewing()) return CE_NONE;

    CommandError e = axis2.autoGoto(AXIS2_SLEW_RATE_DESIRED);
    return e;
  #else
    return CE_GOTO_FAIL;
  #endif
}

float Goto::getTargetAzimuth() {
  float z = targetAzm;
  if (z < 0.0F) z += 360.0F;
  return z;
}

void Goto::setTargetAzimuth(float azm) {
  if (!dome.ready) return;
  // Keep an unreachable target so Goto and Sync can report the limit error.
  // With continuous rotation, Axis selects the nearest equivalent angle.
  targetAzm = azm;
  if (!isfinite(azm)) return;
  #if AXIS1_WRAP != ON
  float z1 = azm - 360.0F; // -360 to 0
  bool valid1 = (z1 >= (float)(AXIS1_LIMIT_MIN) && z1 <= (float)(AXIS1_LIMIT_MAX));

  float z2 = azm;          // 0 to 360
  bool valid2 = (z2 >= (float)(AXIS1_LIMIT_MIN) && z2 <= (float)(AXIS1_LIMIT_MAX));

  if (!valid1 && !valid2) return;
  float currentAzm = axis1.getInstrumentCoordinate();

  if (abs(currentAzm - z2) <= abs(currentAzm - z1) && valid2) {
    targetAzm = z2;
  } else
  if (abs(currentAzm - z1) <= abs(currentAzm - z2) && valid1) {
    targetAzm = z1;
  } else
  if (valid2) {
    targetAzm = z2;
  } else
  if (valid1) {
    targetAzm = z1;
  }
  #endif
}

#if AXIS2_DRIVER_MODEL != OFF
float Goto::getTargetAltitude() { return targetAlt; }

void Goto::setTargetAltitude(float alt) {
  if (!dome.ready) return;
  targetAlt = alt;
}
#endif

void Goto::setHomeTargets() { targetAzm = AXIS1_HOME_DEFAULT; targetAlt = AXIS2_HOME_DEFAULT; }

bool Goto::isAzimuthTargetValid() {
  if (!isfinite(targetAzm)) return false;
  #if AXIS1_WRAP != ON
    if (targetAzm < (float)(AXIS1_LIMIT_MIN) || targetAzm > (float)(AXIS1_LIMIT_MAX)) return false;
  #endif
  return true;
}

bool Goto::isAltitudeTargetValid() {
  #if AXIS2_DRIVER_MODEL != OFF
    if (!isfinite(targetAlt) || targetAlt < (float)(AXIS2_LIMIT_MIN) || targetAlt > (float)(AXIS2_LIMIT_MAX)) return false;
  #endif
  return true;
}

Goto goTo;

#endif
