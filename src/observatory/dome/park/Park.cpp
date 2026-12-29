// Dome parking control
#include "Park.h"

#ifdef DOME_PRESENT

#include "../../../lib/tasks/OnTask.h"
#include "../../../lib/nv/Nv.h"
#include "../../Observatory.h"
#include "../Dome.h"
#include "../home/Home.h"
#include "../../roof/Roof.h"

// load saved park settings after the dome axes initialize
void Park::init() {
  backlashRestorePending = false;
  if (!nv().kv().getOrInit("PARK_SETTINGS", settings)) { initError.nv = true; DLF("WRN: Nv, init failed for PARK_SETTINGS"); }
  state = settings.state;

  const float azimuthMin = AXIS1_WRAP == ON ? -360.0F : AXIS1_LIMIT_MIN;
  const float azimuthMax = AXIS1_WRAP == ON ? 360.0F : AXIS1_LIMIT_MAX;
  bool validPark = true;
  if (!isfinite(settings.position.azimuth) || settings.position.azimuth < azimuthMin || settings.position.azimuth > azimuthMax) {
    settings.position.azimuth = 0.0F;
    validPark = false;
    DLF("ERR: Park.init(): invalid saved park azimuth");
  }
  #if AXIS2_DRIVER_MODEL != OFF
    if (!isfinite(settings.position.altitude) || settings.position.altitude < AXIS2_LIMIT_MIN || settings.position.altitude > AXIS2_LIMIT_MAX) {
      settings.position.altitude = AXIS2_LIMIT_MIN;
      validPark = false;
      DLF("ERR: Park.init(): invalid saved park altitude");
    }
  #endif
  if (!validPark) {
    state = PS_PARK_FAILED;
    settings.state = state;
    initError.value = true;
  }

  if (state == PS_PARKED) {
    axis1.setInstrumentCoordinate(settings.position.azimuth);
    #if AXIS2_DRIVER_MODEL != OFF
      axis2.setInstrumentCoordinate(settings.position.altitude);
    #endif
  }
}

// keep the saved and current park states together
void Park::save() {
  settings.state = state;
  nv().kv().put("PARK_SETTINGS", settings);
}

// move the enabled axes to the saved park position
CommandError Park::request() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif
  if (state == PS_PARKED)      return CE_NONE;
  if (state == PS_PARKING)     return CE_PARK_FAILED;
  if (state == PS_UNPARKING)   return CE_PARK_FAILED;
  if (state == PS_PARK_FAILED) return CE_PARK_FAILED;
  if (dome.isSlewing() || home.state == HS_HOMING) return CE_SLEW_IN_MOTION;

  VLF("MSG: Dome, parking");
  backlashRestorePending = true;
  if (!axis1.isEnabled()) axis1.enable(true);
  axis1.setBacklash(0.0F);
  axis1.setTargetCoordinatePark(settings.position.azimuth);
  CommandError e = axis1.autoGoto(AXIS1_SLEW_RATE_DESIRED);

  #if AXIS2_DRIVER_MODEL != OFF
    if (e == CE_NONE) {
      if (!axis2.isEnabled()) axis2.enable(true);
      axis2.setBacklash(0.0F);
      axis2.setTargetCoordinatePark(settings.position.altitude);
      e = axis2.autoGoto(AXIS2_SLEW_RATE_DESIRED);
      if (e != CE_NONE) {
        axis1.autoSlewAbort();
        state = PS_PARK_FAILED;
        save();
      }
    }
  #endif

  if (e == CE_NONE) {
    state = PS_PARKING;
    save();
  }

  restoreBacklash();
  return e;
}

bool Park::unparkRequiresRestart() {
  if (parkedThisSession && state == PS_PARKED &&
      ((axis1.motor->driverType == SERVO && !axis1.motor->enabled)
      #if AXIS2_DRIVER_MODEL != OFF
        || (axis2.motor->driverType == SERVO && !axis2.motor->enabled)
      #endif
      )) unparkRestartRequired = true;
  return unparkRestartRequired;
}

// align the parked axes and return the dome to operation
CommandError Park::restore() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  if (unparkRequiresRestart()) {
    DLF("WRN: Dome, unpark requires reboot after servo park power-down");
    return CE_PARKED;
  }
  if (state == PS_UNPARKED) return CE_NONE;
  if (state != PS_PARKED) return CE_PARK_FAILED;

  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif

  VF("MSG: Dome, unpark position (Azm="); V(settings.position.azimuth); V("°, Alt="); V(settings.position.altitude); VL(")");

  axis1.enable(true);
  axis1.setBacklash(0.0F);
  axis1.setInstrumentCoordinatePark(settings.position.azimuth);
  axis1.setBacklash(dome.settings.backlash.azimuth);
  axis1.setTargetCoordinate(settings.position.azimuth);
  CommandError e = axis1.autoGoto(AXIS1_SLEW_RATE_DESIRED);

  #if AXIS2_DRIVER_MODEL != OFF
    if (e == CE_NONE) {
      axis2.enable(true);
      axis2.setBacklash(0.0F);
      axis2.setInstrumentCoordinatePark(settings.position.altitude);
      axis2.setBacklash(dome.settings.backlash.altitude);
      axis2.setTargetCoordinate(settings.position.altitude);
      e = axis2.autoGoto(AXIS2_SLEW_RATE_DESIRED);
    }
  #endif

  if (e == CE_NONE) {
    state = PS_UNPARKING;

    // let the axes run while waiting for the unpark alignment to finish
    unsigned long timeout = millis() + 500;
    while (dome.isSlewing() && (long)(millis() - timeout) < 0) {
      if (axis1.motorFault()
          #if AXIS2_DRIVER_MODEL != OFF
            || axis2.motorFault()
          #endif
          ) break;
      tasks.yield();
    }

    bool complete = axis1.motionCompleted() && !axis1.motorFault();
    #if AXIS2_DRIVER_MODEL != OFF
      complete = complete && axis2.motionCompleted() && !axis2.motorFault();
    #endif
    if (!complete) e = CE_PARK_FAILED;
  }

  if (e == CE_NONE) {
    state = PS_UNPARKED;
  } else {
    axis1.autoSlewAbort();
    #if AXIS2_DRIVER_MODEL != OFF
      axis2.autoSlewAbort();
    #endif
    state = PS_PARK_FAILED;
  }
  save();

  return e;
}

// save a stopped dome's current coordinates
CommandError Park::set() {
  if (!dome.ready) return CE_SLEW_ERR_HARDWARE_FAULT;
  #if defined(ROOF_PRESENT) && DOME_SHUTTER_LOCK == ON
    if (!roof.isOpen()) return CE_SLEW_ERR_IN_STANDBY;
  #endif
  if (state == PS_PARKED)      return CE_NONE;
  if (state == PS_PARKING)     return CE_PARK_FAILED;
  if (state == PS_UNPARKING)   return CE_PARK_FAILED;
  if (state == PS_PARK_FAILED) return CE_PARK_FAILED;
  if (dome.isSlewing() || home.state == HS_HOMING || axis1.getFrequencySteps() != 0.0F
      #if AXIS2_DRIVER_MODEL != OFF
        || axis2.getFrequencySteps() != 0.0F
      #endif
      ) return CE_SLEW_IN_MOTION;

  VLF("MSG: Dome, setting park position");
  settings.position.azimuth = axis1.getInstrumentCoordinate();
  #if AXIS2_DRIVER_MODEL != OFF
    settings.position.altitude = axis2.getInstrumentCoordinate();
  #else
    settings.position.altitude = NAN;
  #endif

  save();
  return CE_NONE;
}

// wait for parking and any abort deceleration to finish before restoring backlash
void Park::restoreBacklash() {
  if (!dome.ready) return;
  if (!backlashRestorePending || state == PS_PARKING ||
      state == PS_PARKED || dome.isSlewing()) return;

  axis1.setBacklash(dome.settings.backlash.azimuth);
  #if AXIS2_DRIVER_MODEL != OFF
    axis2.setBacklash(dome.settings.backlash.altitude);
  #endif
  backlashRestorePending = false;
}

// clear an interrupted park without treating it as a successful arrival
void Park::requestAborted() {
  if (!dome.ready) return;
  if (state == PS_PARKING) {
    state = PS_UNPARKED;
    save();
    DLF("WRN: Dome, parking aborted");
  }
}

// finish parking only after both axes stop
void Park::requestDone(bool success) {
  if (!dome.ready) return;
  state = success ? PS_PARKED : PS_PARK_FAILED;
  if (success) parkedThisSession = true;
  restoreBacklash();
  save();
  axis1.enable(false);
  #if AXIS2_DRIVER_MODEL != OFF
    axis2.enable(false);
  #endif
  unparkRequiresRestart();
  if (success) { DLF("MSG: Dome, parking completed"); }
  else { DLF("ERR: Dome, parking failed"); }
}

// clear park failure after the physical position reference is established
void Park::reset() {
  if (!dome.ready) return;
  state = PS_UNPARKED;
  restoreBacklash();
  save();
}

Park park;

#endif
