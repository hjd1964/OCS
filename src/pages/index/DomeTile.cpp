// dome -----------------------------------------------------------------------
#include "DomeTile.h"

#if DOME == ON
  #include "../../observatory/dome/Dome.h"

  void domeTile() {
    char temp[300];

    strcpy_P(temp, htmlDomeBegin);
    www.sendContent(temp);

    if (dome.ready) {
      char pos[16];
      sprintf_P(temp, htmlDomeStatus, dome.statusMessage()); www.sendContent(temp);

      #if AXIS2_DRIVER_MODEL != OFF
        sprintF(pos, "%1.1f", dome.getAltitude());
        sprintf_P(temp, htmlDomeAltitudeStatus, pos); www.sendContent(temp);
      #endif

      sprintF(pos, "%1.1f", dome.getAzimuth());
      sprintf_P(temp, htmlDomeAzimuthStatus, pos); www.sendContent(temp);
    } else {
      www.sendContent("&nbsp;&nbsp;" L_INIT_FAILED "</div></div>");
      return;
    }

    strcpy_P(temp, htmlDomeControlsBegin); www.sendContent(temp);

    #if AXIS2_DRIVER_MODEL != OFF
      sprintf_P(temp, htmlDomeAltitude, (int)round(dome.getTargetAltitude())); www.sendContent(temp);
    #endif
    sprintf_P(temp, htmlDomeAzimuth, (int)round(dome.getTargetAzimuth())); www.sendContent(temp);

    strcpy_P(temp, htmlDomeGoto); www.sendContent(temp);

    strcpy_P(temp, htmlDomeStop); www.sendContent(temp);

    strcpy_P(temp, htmlDomeHome); www.sendContent(temp);

    strcpy_P(temp, htmlDomePark1); www.sendContent(temp);
    strcpy_P(temp, htmlDomePark2); www.sendContent(temp);

    strcpy_P(temp, htmlDomeControlsEnd); www.sendContent(temp);

    strcpy_P(temp, htmlDomeEnd);
    www.sendContent(temp);
  }

  void domeTileAjax() {
    if (!dome.ready) {
      www.sendContent("dome_sta|" L_INIT_FAILED "\ndome_alt|--\ndome_azm|--\n");
      return;
    }
    char temp[40];

    www.sendContent("dome_sta|"); www.sendContent(dome.statusMessage()); www.sendContent("\n");

    sprintF(temp, "%1.1f&nbsp;&deg;", dome.getAltitude());
    www.sendContent("dome_alt|"); www.sendContent(temp); www.sendContent("\n");

    sprintF(temp, "%1.1f&nbsp;&deg;", dome.getAzimuth());
    www.sendContent("dome_azm|"); www.sendContent(temp); www.sendContent("\n");

    // target inputs, the page skips these while the user is editing them
    #if AXIS2_DRIVER_MODEL != OFF
      sprintf(temp, "altitude&%d\n", (int)round(dome.getTargetAltitude()));
      www.sendContent(temp);
    #endif
    sprintf(temp, "azimuth&%d\n", (int)round(dome.getTargetAzimuth()));
    www.sendContent(temp);
  }

  void domeTileGet() {
    if (!dome.ready) return;
    String azm = www.arg("dome_azm");
    if (!azm.equals(EmptyStr)) {
      double z;
      if (!convert.atof2(azm.c_str(), &z) || z < 0.0 || z > 360.0) return;
      dome.setTargetAzimuth(z);
    }

    #if AXIS2_DRIVER_MODEL != OFF
      String alt = www.arg("dome_alt");
      if (!alt.equals(EmptyStr)) {
        double a;
        if (!convert.atof2(alt.c_str(), &a) || a < 0.0 || a > 90.0) return;
        dome.setTargetAltitude(a);
      }
    #endif

    String s = www.arg("dome");
    if (!s.equals(EmptyStr)) {
      if (s.equals("goto")) dome.gotoTarget();
      if (s.equals("sync")) dome.syncAzimuthTarget();
      if (s.equals("stop")) dome.stop();
      if (s.equals("home")) dome.findHome();
      if (s.equals("reset")) dome.reset();
      if (s.equals("park")) dome.park();
      if (s.equals("unpark")) dome.unpark();
      if (s.equals("setpark")) dome.setpark();
    }
  }

#endif
