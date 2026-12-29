// Dome homing control
#include "Home.h"

#ifdef DOME_PRESENT

#include "../Dome.h"
#include "../park/Park.h"
#include "../../roof/Roof.h"

void Home::init() {
  state = HS_NONE;
  failed = false;
}

// start homing, including switch-based recovery from a park failure
CommandError Home::request() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif
  if (park.state != PS_UNPARKED) {
    #if AXIS1_SENSE_HOME != OFF && (AXIS2_DRIVER_MODEL == OFF || AXIS2_SENSE_HOME != OFF)
      // Recovery must establish every enabled axis from its home switch.
      if (park.state != PS_PARK_FAILED) return CE_PARKED;
    #else
      return CE_PARKED;
    #endif
  }
  if (dome.isSlewing() || state == HS_HOMING || axis1.getFrequencySteps() != 0.0F
    #if AXIS2_DRIVER_MODEL != OFF
      || axis2.getFrequencySteps() != 0.0F
    #endif
  ) return CE_SLEW_IN_MOTION;

  park.restoreBacklash();
  goTo.setHomeTargets();

  CommandError e = CE_NONE;
  bool homeSearch = false;

  #if AXIS1_SENSE_HOME != OFF
    if (!axis1.isEnabled()) axis1.enable(true);
    axis1.setFrequencySlew(AXIS1_SLEW_RATE_DESIRED);
    e = axis1.autoSlewHome();
    if (e == CE_NONE) homeSearch = true;
  #else
    e = goTo.requestAzimuth();
  #endif

  #if AXIS2_DRIVER_MODEL != OFF
    if (e == CE_NONE) {
      #if AXIS2_SENSE_HOME != OFF
        if (!axis2.isEnabled()) axis2.enable(true);
        axis2.setFrequencySlew(AXIS2_SLEW_RATE_DESIRED);
        e = axis2.autoSlewHome();
        if (e == CE_NONE) homeSearch = true;
      #else
        e = goTo.requestAltitude();
      #endif
      if (e != CE_NONE) {
        axis1.autoSlewAbort();
        state = HS_NONE;
      }
    }
  #endif
  if (e == CE_NONE) {
    state = homeSearch ? HS_HOMING : HS_NONE;
    failed = false;
  }
  return e;
}

// establish the physical home reference after both axes stop
CommandError Home::reset() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  if (dome.isSlewing() || axis1.getFrequencySteps() != 0.0F
    #if AXIS2_DRIVER_MODEL != OFF
      || axis2.getFrequencySteps() != 0.0F
    #endif
  ) return CE_SLEW_IN_MOTION;

  VLF("MSG: Dome, reset at home");
  CommandError e = axis1.resetPosition(AXIS1_HOME_DEFAULT);
  if (e != CE_NONE) return e;
  #if AXIS2_DRIVER_MODEL != OFF
    e = axis2.resetPosition(AXIS2_HOME_DEFAULT);
    if (e != CE_NONE) return e;
  #endif

  axis1.enable(false);
  #if AXIS2_DRIVER_MODEL != OFF
    axis2.enable(false);
  #endif
  state = HS_NONE;
  failed = false;
  park.reset();
  return CE_NONE;
}

// compare to the configured home using each axis's active position scale
bool Home::isHome() {
  if (!dome.ready) return false;
  if (dome.isSlewing() || state == HS_HOMING || axis1.getFrequencySteps() != 0.0F
      #if AXIS2_DRIVER_MODEL != OFF
        || axis2.getFrequencySteps() != 0.0F
      #endif
      ) return false;

  double homeAzimuth = round(AXIS1_HOME_DEFAULT * axis1.getStepsPerMeasure()) / axis1.getStepsPerMeasure();
  double azimuthError = axis1.getInstrumentCoordinate() - homeAzimuth;
  #if AXIS1_WRAP == ON
    azimuthError = remainder(azimuthError, 360.0);
  #endif
  if (!(fabs(azimuthError) <= 0.5 / axis1.getStepsPerMeasure())) return false;
  #if AXIS2_DRIVER_MODEL != OFF
    double homeAltitude = round(AXIS2_HOME_DEFAULT * axis2.getStepsPerMeasure()) / axis2.getStepsPerMeasure();
    if (!(fabs(axis2.getInstrumentCoordinate() - homeAltitude) <=
          0.5 / axis2.getStepsPerMeasure())) return false;
  #endif
  return true;
}

void Home::requestAborted() {
  if (!dome.ready) return;
  if (state == HS_HOMING) { DLF("WRN: Dome, homing aborted"); }
  state = HS_NONE;
}

void Home::requestDone(bool success) {
  if (!dome.ready) return;
  state = HS_NONE;
  if (success) {
    if (reset() != CE_NONE) failed = true;
  } else failed = true;
  if (failed) { DLF("ERR: Dome, homing failed"); }
  else { DLF("MSG: Dome, homing completed"); }
}

Home home;

#endif
