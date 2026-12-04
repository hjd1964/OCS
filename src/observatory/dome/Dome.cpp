// Dome control
#include "Dome.h"

#ifdef DOME_PRESENT

#include "../../lib/tasks/OnTask.h"
#include "../../lib/nv/Nv.h"

#include "../../observatory/Observatory.h"
#include "../roof/Roof.h"

void domeWrapper() { dome.monitor(); }

// initialize dome
void Dome::init() {
  ready = false;
  home.init();
  goTo.init();
  // wait a moment for any background processing that may be needed
  delay(1000);

  // Load saved settings, or persist the member's defaults on a new volume.
  if (!nv().kv().getOrInit("DOME_SETTINGS", settings)) { initError.nv = true; DLF("WRN: Nv, init failed for DOME_SETTINGS"); }

  if (!isfinite(settings.backlash.azimuth) || settings.backlash.azimuth < 0.0F || settings.backlash.azimuth > 10.0F) {
    settings.backlash.azimuth = 0.0F;
    initError.value = true;
    DLF("ERR, Dome.init(): invalid saved azimuth backlash (set to 0 deg)");
  }
  if (!isfinite(settings.backlash.altitude) || settings.backlash.altitude < 0.0F || settings.backlash.altitude > 10.0F) {
    settings.backlash.altitude = 0.0F;
    initError.value = true;
    DLF("ERR, Dome.init(): invalid saved altitude backlash (set to 0 deg)");
  }
  VLF("MSG: Dome, init (Axis1)");
  if (!axis1.init(&motor1)) { DLF("ERR: Axis1, no motion controller exiting!"); return; }
  axis1.resetPosition(AXIS1_HOME_DEFAULT);
  axis1.setBacklash(settings.backlash.azimuth);
  axis1.setFrequencyMax(AXIS1_SLEW_RATE_DESIRED);
  axis1.setFrequencyMin(0.01F);
  axis1.setFrequencySlew(AXIS1_SLEW_RATE_DESIRED);
  axis1.setSlewAccelerationTime(AXIS1_ACCELERATION_TIME);
  axis1.setSlewAccelerationTimeAbort(AXIS1_RAPID_STOP_TIME);
  if (AXIS1_POWER_DOWN == ON) axis1.setPowerDownTime(DEFAULT_POWER_DOWN_TIME);

  if (AXIS1_WRAP == ON) {
    axis1.coordinateWrap(360.0);
    axis1.setLimitMin(-360.0F);
    axis1.setLimitMax(360.0F);
  }

  #if AXIS2_DRIVER_MODEL != OFF
    VLF("MSG: Dome, init (Axis2)");
    if (!axis2.init(&motor2)) { DLF("ERR: Axis2, no motion controller exiting!"); return; }
    axis2.resetPosition(AXIS2_HOME_DEFAULT);
    axis2.setBacklash(settings.backlash.altitude);
    axis2.setFrequencyMax(AXIS2_SLEW_RATE_DESIRED);
    axis2.setFrequencyMin(0.01F);
    axis2.setFrequencySlew(AXIS2_SLEW_RATE_DESIRED);
    axis2.setSlewAccelerationTime(AXIS2_ACCELERATION_TIME);
    axis2.setSlewAccelerationTimeAbort(AXIS2_RAPID_STOP_TIME);
    if (AXIS2_POWER_DOWN == ON) axis2.setPowerDownTime(DEFAULT_POWER_DOWN_TIME);
  #endif

  ::park.init();

  // start monitor task
  VF("MSG: Dome, start monitor task (rate 100ms priority 6)... ");
  if (tasks.add(100, 0, true, 6, domeWrapper, "DomeMon")) {
    VLF("success");
    ready = true;
  } else { VLF("FAILED!"); }
}

// reset dome at the home position
CommandError Dome::reset() {
  return home.reset();
}

// dome goto targets on all enabled axes
CommandError Dome::gotoTarget() {
  return goTo.request();
}

// dome goto azimuth
CommandError Dome::gotoAzimuthTarget() {
  return goTo.requestAzimuth();
}

// dome sync azimuth
CommandError Dome::syncAzimuthTarget() {
  return goTo.requestSync();
}

// dome goto altitude
CommandError Dome::gotoAltitudeTarget() {
  return goTo.requestAltitude();
}

// move to the home position
CommandError Dome::findHome() {
  return home.request();
}

// stop slew
void Dome::stop() {
  if (!ready) return;
  if (isSlewing() || home.state == HS_HOMING) {
    ::park.requestAborted();
    axis1.autoSlewAbort();
    #if AXIS2_DRIVER_MODEL != OFF
      axis2.autoSlewAbort();
    #endif
    home.requestAborted();
    ::park.restoreBacklash();
  }
}

// dome park
CommandError Dome::park() {
  return ::park.request();
}

// dome unpark
CommandError Dome::unpark() {
  return ::park.restore();
}

// dome set park
CommandError Dome::setpark() {
  return ::park.set();
}

// check if dome is slewing
bool Dome::isSlewing() {
  if (!ready) return false;
  return
    (axis1.isSlewing()
    #if AXIS2_DRIVER_MODEL != OFF
      || axis2.isSlewing()
    #endif
    );
}

// check if dome is parked
bool Dome::isParked() {
  return ready && ::park.state == PS_PARKED;
}

// check the configured home position within half a step on each enabled axis
bool Dome::isHome() {
  return home.isHome();
}

// return dome status message
const char* Dome::statusMessage() {
  if (!ready) return L_INIT_FAILED;
  if (::park.state == PS_PARKED) sstrcpy(statusMsg, L_PARKED); else
  if (::park.state == PS_PARKING) sstrcpy(statusMsg, L_PARKING); else
  if (::park.state == PS_PARK_FAILED) sstrcpy(statusMsg, L_PARK_FAILED); else
  if (isSlewing()) sstrcpy(statusMsg, L_SLEWING); else
  if (home.failed) sstrcpy(statusMsg, L_HOME_FAILED); else sstrcpy(statusMsg, L_STOPPED);
  return statusMsg;
}

// poll dome to monitor motion
void Dome::monitor() {
  if (!ready) return;
  if (isSlewing()) {
    if (axis1.motorFault()
        #if AXIS2_DRIVER_MODEL != OFF
          || axis2.motorFault()
        #endif
        ) {
      axis1.autoSlewAbort();
      #if AXIS2_DRIVER_MODEL != OFF
        axis2.autoSlewAbort();
      #endif
    }
    if (isSlewing()) return;
  }
  ::park.restoreBacklash();
  if (::park.state != PS_PARKING && home.state != HS_HOMING) return;

  bool complete = axis1.motionCompleted() && !axis1.motorFault();
  #if AXIS2_DRIVER_MODEL != OFF
    complete = complete && axis2.motionCompleted() && !axis2.motorFault();
  #endif

  if (::park.state == PS_PARKING) {
    ::park.requestDone(complete);
  } else
  if ((::park.state == PS_UNPARKED || ::park.state == PS_PARK_FAILED) && home.state == HS_HOMING) {
    home.requestDone(complete);
  }
}

Dome dome;

#endif
