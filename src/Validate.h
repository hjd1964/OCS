// -----------------------------------------------------------------------------------
// Validate current configuration
#pragma once

#if STEP_DIR_PIO != OFF && STEP_DIR_PIO != ON
  #error "Configuration (Config.h): STEP_DIR_PIO must be OFF or ON."
#endif
#if STEP_DIR_PIO == ON
  #if STEP_WAVE_FORM != PULSE && STEP_WAVE_FORM != SQUARE
    #error "Configuration (Config.h): STEP_DIR_PIO requires STEP_WAVE_FORM SQUARE or PULSE."
  #endif
  #if defined(__MBED__) || !(defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350) || defined(PICO_RP2350))
    #error "Configuration (Config.h): STEP_DIR_PIO requires the Arduino-Pico RP2040/RP2350 core."
  #endif
  #if !defined(STEP_DIR_MOTOR_PRESENT)
    #error "Configuration (Config.h): STEP_DIR_PIO requires a local step/dir axis."
  #endif
  #if !defined(__MBED__) && (defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350))
    #include <hardware/pio.h>
    #if (defined(AXIS1_STEP_DIR_PRESENT) + defined(AXIS2_STEP_DIR_PRESENT) + \
         defined(AXIS3_STEP_DIR_PRESENT) + defined(AXIS4_STEP_DIR_PRESENT) + \
         defined(AXIS5_STEP_DIR_PRESENT) + defined(AXIS6_STEP_DIR_PRESENT) + \
         defined(AXIS7_STEP_DIR_PRESENT) + defined(AXIS8_STEP_DIR_PRESENT) + \
         defined(AXIS9_STEP_DIR_PRESENT)) > NUM_PIOS*2
      #error "Configuration (Config.h): STEP_DIR_PIO supports at most four step/dir axes on RP2040 or six on RP2350."
    #endif
  #endif
#endif

// Pinmap
#if PINMAP != OFF && (PINMAP < PINMAP_FIRST || PINMAP > PINMAP_LAST)
  #error "Configuration (Config.h): Unrecognized PINMAP must OFF or set to a known pinmap."
#endif

// Ethernet setup
#if RESPONSE_INTERVAL < 500 || RESPONSE_INTERVAL > 10000
  #error "Configuration (Config.h): RESPONSE_INTERVAL must be a number between 500 and 10000 (milliseconds.)"
#endif

#if (ETHERNET_RESET_PIN < 0 || ETHERNET_RESET_PIN > 54) && ETHERNET_RESET_PIN != OFF
  #error "Configuration (Config.h): ETHERNET_RESET_PIN must OFF or a number between 0 and 54 (Pin#.)"
#endif

#if WATCHDOG != OFF && WATCHDOG != ON
  #error "Configuration (Config.h): WATCHDOG must be either ON or OFF."
#endif

#if (CONNECT_CHECK_HOURS < 1 || CONNECT_CHECK_HOURS > 48) && CONNECT_CHECK_HOURS != OFF && DEBUG_CONNECT_CHECK == OFF
  #error "Configuration (Config.h): CONNECT_CHECK_HOURS must OFF or a number between 1 and 48 (Hours.)"
#endif

#if CONNECT_FAIL_WATCHDOG != OFF && CONNECT_FAIL_WATCHDOG != ON
  #error "Configuration (Config.h): CONNECT_FAIL_WATCHDOG must be either ON or OFF."
#endif

#if CONNECT_FAIL_WATCHDOG == ON && WATCHDOG != ON
  #error "Configuration (Config.h): CONNECT_FAIL_WATCHDOG ON requires WATCHDOG ON."
#endif

// Website colors setup
#if COLORS_DARK_THEME != OFF && COLORS_DARK_THEME != ON
  #error "Configuration (Config.h): COLORS_DARK_THEME must be either ON or OFF."
#endif

// Time setup
#if TIME_ZONE<-12 || TIME_ZONE>14
  #error "Configuration (Config.h): TIME_ZONE must be a number between -12 and 13 (hours.)"
#endif

#if (TIME_DISPLAY != STD) && (TIME_DISPLAY != UT1)
  #error "Configuration (Config.h): TIME_DISPLAY must be either STD or UT1."
#endif

// Status
#if (TIME_LOCATION_SOURCE != DS3231) && (TIME_LOCATION_SOURCE != DS3234) && (TIME_LOCATION_SOURCE != GPS) && \
    (TIME_LOCATION_SOURCE != NTP) && (TIME_LOCATION_SOURCE != SD3031) && (TIME_LOCATION_SOURCE != TEENSY)
  #error "Configuration (Config.h): TIME_LOCATION_SOURCE must be either DS3231, DS3234, GPS, NTP, SD3031 or TEENSY"
#endif

#if TIME_LOCATION_SOURCE == GPS
  #if SERIAL_GPS == OFF
    #error "Configuration (Config.h): GPS requires SERIAL_GPS to select a dedicated serial port."
  #endif
  #if SERIAL_GPS_BAUD <= 0
    #error "Configuration (Config.h): SERIAL_GPS_BAUD must be a positive baud rate."
  #endif
  #if GPS_TIMEOUT_MINUTES < 0 || GPS_MIN_WAIT_MINUTES < 0
    #error "Configuration (Extended.config.h): GPS timeout and stabilization wait must be zero or positive minutes."
  #endif
#endif

#if (STAT_MAINS_SENSE < 1 || STAT_MAINS_SENSE > 8) && STAT_MAINS_SENSE != OFF
  #error "Configuration (Config.h): STAT_MAINS_SENSE must OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if (STAT_MAINS_CURRENT_ANALOG < 1 || STAT_MAINS_CURRENT_ANALOG > 16) && STAT_MAINS_CURRENT_ANALOG != OFF
  #error "Configuration (Config.h): STAT_MAINS_CURRENT_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if (STAT_MAINS_AUX_CURRENT_ANALOG < 1 || STAT_MAINS_AUX_CURRENT_ANALOG > 16) && STAT_MAINS_AUX_CURRENT_ANALOG != OFF
  #error "Configuration (Config.h): STAT_MAINS_AUX_CURRENT_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if (STAT_MAINS_SAFETY_DELAY < 1 || STAT_MAINS_SAFETY_DELAY > 600) && STAT_MAINS_SAFETY_DELAY != OFF
  #error "Configuration (Config.h): STAT_MAINS_SAFETY_DELAY must OFF or between 1 and 600 (s.)"
#endif

#if (STAT_DC_VOLTAGE_ANALOG < 1 || STAT_DC_VOLTAGE_ANALOG > 16) && STAT_DC_VOLTAGE_ANALOG != OFF
  #error "Configuration (Config.h): STAT_DC_VOLTAGE_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if (STAT_DC_CURRENT_ANALOG < 1 || STAT_DC_CURRENT_ANALOG > 16) && STAT_DC_CURRENT_ANALOG != OFF
  #error "Configuration (Config.h): STAT_DC_CURRENT_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if (STAT_BATTERY_VOLTAGE_ANALOG < 1 || STAT_BATTERY_VOLTAGE_ANALOG > 16) && STAT_BATTERY_VOLTAGE_ANALOG != OFF
  #error "Configuration (Config.h): STAT_BATTERY_VOLTAGE_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if (STAT_BATTERY_CURRENT_ANALOG < 1 || STAT_BATTERY_CURRENT_ANALOG > 16) && STAT_BATTERY_CURRENT_ANALOG != OFF
  #error "Configuration (Config.h): STAT_BATTERY_CURRENT_ANALOG must OFF or between 1 and 16 (ASENSE#.)"
#endif

#if STAT_PROCESSOR_RAM != OFF && !defined(__AVR_ATmega2560__)
  #error "Configuration (Config.h): STAT_PROCESSOR_RAM ON is only supported on the Mega2560."
#endif

// Weather
#if WEATHER != OFF && WEATHER != ON
  #error "Configuration (Config.h): WEATHER, OCS website weather panel display, must OFF or ON."
#endif

#if WEATHER == ON && !defined(WEATHER_PRESENT)
  #error "Configuration (Config.h): WEATHER, OCS website weather panel display enabled but not setup."
#endif

#if WEATHER_CHARTS != OFF && WEATHER_CHARTS != ON
  #error "Configuration (Config.h): WEATHER_CHARTS, OCS website weather graphic charts, must OFF or ON."
#endif

#if WEATHER_CHARTS != OFF && WEATHER_CHARTS != ON
  #error "Configuration (Config.h): WEATHER, OCS website weather charts option, must OFF or ON."
#endif

#if WEATHER_SENSOR_TIMEOUT < 0 || WEATHER_SENSOR_TIMEOUT > 3600
  #error "Configuration (Config.h): WEATHER_SENSOR_TIMEOUT must be between 0 and 3600 (seconds; 0 disables expiry.)"
#endif

#if WEATHER_TEMPERATURE != OFF && WEATHER_TEMPERATURE != ON
  #error "Configuration (Config.h): WEATHER_TEMPERATURE, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_PRESSURE != OFF && WEATHER_PRESSURE != ON
  #error "Configuration (Config.h): WEATHER_PRESSURE, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_NOMINAL_PRESSURE<500 || WEATHER_NOMINAL_PRESSURE>1050
  #error "Configuration (Config.h): WEATHER_NOMINAL_PRESSURE must be a number between 500 and 1050 (mb.)"
#endif

#if WEATHER_ALTITUDE<-86 || WEATHER_ALTITUDE>5000
  #error "Configuration (Config.h): WEATHER_ALTITUDE must be a number between -86 and 5000 (meters.)"
#endif

#if WEATHER_HUMIDITY != OFF && WEATHER_HUMIDITY != ON
  #error "Configuration (Config.h): WEATHER_HUMIDITY, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_WIND_SPD != OFF && WEATHER_WIND_SPD != ON
  #error "Configuration (Config.h): WEATHER_WIND_SPD, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_WIND_SPD_THRESHOLD<0 || WEATHER_WIND_SPD_THRESHOLD>100
  #error "Configuration (Config.h): WEATHER_WIND_SPD_THRESHOLD must be a number between 0 and 100 (kph.)"
#endif

#if WEATHER_WIND_ACCUMULATE != OFF && (WEATHER_WIND_ACCUMULATE<1 || WEATHER_WIND_ACCUMULATE>20)
  #error "Configuration (Config.h): WEATHER_WIND_ACCUMULATE must be OFF or a number between 1 and 20 (secs*(kph > thres))"
#endif

#if WEATHER_SENSOR_WIND_CUP != OFF && (WEATHER_SENSOR_WIND_CUP<1 || WEATHER_SENSOR_WIND_CUP>8)
  #error "Configuration (Config.h): WEATHER_SENSOR_WIND_CUP must OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if WEATHER_SENSOR_WIND_CUP != OFF && WEATHER_SENSOR_WIND_EDGE != FALLING && WEATHER_SENSOR_WIND_EDGE != RISING
  #error "Configuration (Config.h): WEATHER_SENSOR_WIND_EDGE must RISING or FALLING"
#endif

#if WEATHER_SENSOR_WIND_CUP_DB != OFF && (WEATHER_SENSOR_WIND_CUP_DB<1 || WEATHER_SENSOR_WIND_CUP_DB>100)
  #error "Configuration (Config.h): WEATHER_SENSOR_WIND_CUP_DB must OFF or a number between 1 and 100 (ms.)"
#endif

#if WEATHER_SKY_QUAL != OFF && WEATHER_SKY_QUAL != ON
  #error "Configuration (Config.h): WEATHER_SKY_QUAL, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_RAIN != OFF && WEATHER_RAIN != ON
  #error "Configuration (Config.h): WEATHER_RAIN, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_CLOUD_CVR != OFF && WEATHER_CLOUD_CVR != ON
  #error "Configuration (Config.h): WEATHER_RAIN, OCS temperature input, must OFF or ON."
#endif

#if WEATHER_SAFE_THRESHOLD<-25 || WEATHER_SAFE_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_SAFE_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_VCLR_THRESHOLD<-25 || WEATHER_VCLR_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_VCLR_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_CLER_THRESHOLD<-25 || WEATHER_CLER_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_CLER_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_HAZE_THRESHOLD<-25 || WEATHER_HAZE_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_HAZE_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_OVRC_THRESHOLD<-25 || WEATHER_OVRC_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_OVRC_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_CLDY_THRESHOLD<-25 || WEATHER_CLDY_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_CLDY_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

#if WEATHER_VCLD_THRESHOLD<-25 || WEATHER_VCLD_THRESHOLD>0
  #error "Configuration (Config.h): WEATHER_VCLD_THRESHOLD must be a number between -25 and 0 (Deg. C.)"
#endif

// Power control
#if POWER != OFF && POWER != ON
  #error "Configuration (Config.h): POWER, OCS website power panel display, must OFF or ON."
#endif

#if POWER == ON && !defined(POWER_PRESENT)
  #error "Configuration (Config.h): POWER, OCS website power panel display enabled but not setup."
#endif

#if (POWER_DEVICE1_RELAY < 1 || POWER_DEVICE1_RELAY > 18) && POWER_DEVICE1_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE1_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE1_MEMORY != OFF && POWER_DEVICE1_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE1_MEMORY must OFF or ON."
#endif

#if (POWER_DEVICE2_RELAY < 1 || POWER_DEVICE2_RELAY > 18) && POWER_DEVICE2_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE2_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE2_MEMORY != OFF && POWER_DEVICE2_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE2_MEMORY must OFF or ON."
#endif

#if (POWER_DEVICE3_RELAY < 1 || POWER_DEVICE3_RELAY > 18) && POWER_DEVICE3_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE3_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE3_MEMORY != OFF && POWER_DEVICE3_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE3_MEMORY must OFF or ON."
#endif

#if (POWER_DEVICE4_RELAY < 1 || POWER_DEVICE4_RELAY > 18) && POWER_DEVICE4_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE4_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE4_MEMORY != OFF && POWER_DEVICE4_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE4_MEMORY must OFF or ON."
#endif

#if (POWER_DEVICE5_RELAY < 1 || POWER_DEVICE5_RELAY > 18) && POWER_DEVICE5_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE5_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE5_MEMORY != OFF && POWER_DEVICE5_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE5_MEMORY must OFF or ON."
#endif

#if (POWER_DEVICE6_RELAY < 1 || POWER_DEVICE6_RELAY > 18) && POWER_DEVICE6_RELAY != OFF
  #error "Configuration (Config.h): POWER_DEVICE6_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if POWER_DEVICE6_MEMORY != OFF && POWER_DEVICE6_MEMORY != ON
  #error "Configuration (Config.h): POWER_DEVICE6_MEMORY must OFF or ON."
#endif

// Thermostat
#if THERMOSTAT_SENSOR_TIMEOUT < 0 || THERMOSTAT_SENSOR_TIMEOUT > 3600
  #error "Configuration (Config.h): THERMOSTAT_SENSOR_TIMEOUT must be between 0 and 3600 (seconds; 0 disables expiry.)"
#endif

#if THERMOSTAT != OFF && THERMOSTAT != ON
  #error "Configuration (Config.h): THERMOSTAT, OCS website thermostat panel display, must OFF or ON."
#endif

#if THERMOSTAT == ON && !defined(THERMOSTAT_PRESENT)
  #error "Configuration (Config.h): THERMOSTAT, OCS website thermostat display enabled but not setup."
#endif

#if (HEAT_RELAY < 1 || HEAT_RELAY > 18) && HEAT_RELAY != OFF
  #error "Configuration (Config.h): HEAT_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (COOL_RELAY < 1 || COOL_RELAY > 18) && COOL_RELAY != OFF
  #error "Configuration (Config.h): COOL_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if THERMOSTAT_HUMIDITY != OFF && THERMOSTAT_HUMIDITY != ON
  #error "Configuration (Config.h): THERMOSTAT_HUMIDITY, OCS website thermostat humidity display, must OFF or ON."
#endif

#if (HUMIDITY_RELAY < 1 || HUMIDITY_RELAY > 18) && HUMIDITY_RELAY != OFF
  #error "Configuration (Config.h): HUMIDITY_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if HEAT_WITH_ROOF_OPEN != OFF && HEAT_WITH_ROOF_OPEN != ON
  #error "Configuration (Config.h): HEAT_WITH_ROOF_OPEN, Heat control whilst roof is open, must OFF or ON."
#endif

#if COOL_WITH_ROOF_OPEN != OFF && COOL_WITH_ROOF_OPEN != ON
  #error "Configuration (Config.h): COOL_WITH_ROOF_OPEN, Cool control whilst roof is open, must OFF or ON."
#endif

#if HUMIDITY_WITH_ROOF_OPEN != OFF && HUMIDITY_WITH_ROOF_OPEN != ON
  #error "Configuration (Config.h): HUMIDITY_WITH_ROOF_OPEN, Dehumidify control whilst roof is open, must OFF or ON."
#endif

// Lighting
#if LIGHT != OFF && LIGHT != ON
  #error "Configuration (Config.h): LIGHT, OCS website lighting panel display, must OFF or ON."
#endif

#if LIGHT == ON && !defined(LIGHT_PRESENT)
  #error "Configuration (Config.h): LIGHT, OCS website light display enabled but not setup."
#endif

#if (LIGHT_WRW_RELAY < 1 || LIGHT_WRW_RELAY > 18) && LIGHT_WRW_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_WRW_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (LIGHT_WRR_RELAY < 1 || LIGHT_WRR_RELAY > 18) && LIGHT_WRR_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_WRR_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (LIGHT_ORW_RELAY < 1 || LIGHT_ORW_RELAY > 18) && LIGHT_ORW_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_ORW_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (LIGHT_ORR_RELAY < 1 || LIGHT_ORR_RELAY > 18) && LIGHT_ORR_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_ORR_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (LIGHT_OUTSIDE_RELAY < 1 || LIGHT_OUTSIDE_RELAY > 18) && LIGHT_OUTSIDE_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_OUTSIDE_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (LIGHT_SW_SENSE < 1 || LIGHT_SW_SENSE > 8) && LIGHT_SW_SENSE != OFF
  #error "Configuration (Config.h): LIGHT_SW_SENSE must OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if (LIGHT_STRIP_DATA_PIN < 0 || LIGHT_STRIP_DATA_PIN > 127) && LIGHT_STRIP_DATA_PIN != OFF
  #error "Configuration (Config.h): LIGHT_STRIP_DATA_PIN must OFF or a number between 0 and 127 (microcontroller pin#.)"
#endif

#if LIGHT_STRIP_COUNT < 1 || LIGHT_STRIP_COUNT > 1200
  #error "Configuration (Config.h): LIGHT_STRIP_COUNT must a number between 1 and 1200 (number of addressable LED controller chips.)"
#endif

#if (LIGHT_STRIP_POWER_RELAY < 1 || LIGHT_STRIP_POWER_RELAY > 18) && LIGHT_STRIP_POWER_RELAY != OFF
  #error "Configuration (Config.h): LIGHT_STRIP_POWER_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

// ROOF
#if ROOF != OFF && ROOF != ON
  #error "Configuration (Config.h): ROOF, OCS website roll off roof control display, must OFF or ON."
#endif

#if ROOF == ON && !defined(ROOF_PRESENT)
  #error "Configuration (Config.h): ROOF, OCS website roof/shutter control display enabled but not setup."
#endif

#if ROOF_USER_SAFETY_OVERRIDE != OFF && ROOF_USER_SAFETY_OVERRIDE != ON
  #error "Configuration (Config.h): ROOF_USER_SAFETY_OVERRIDE, OCS website ROOF safety override control display, must OFF or ON."
#endif

#if ROOF_AUTOCLOSE_DAWN != OFF && ROOF_AUTOCLOSE_DAWN != ON
  #error "Configuration (Config.h): ROOF_AUTOCLOSE_DAWN, OCS website ROOF automatic close at dawn control display, must OFF or ON."
#endif

#if ROOF_AUTOCLOSE_DAWN_DEFAULT != OFF && ROOF_AUTOCLOSE_DAWN_DEFAULT != ON
  #error "Configuration (Config.h): ROOF_AUTOCLOSE_DAWN_DEFAULT, OCS website ROOF automatic close at dawn default state, must OFF or ON."
#endif

#if ROOF_AUTOCLOSE_SAFETY != OFF && ROOF_AUTOCLOSE_SAFETY != ON
  #error "Configuration (Config.h): ROOF_AUTOCLOSE_SAFETY, OCS website ROOF automatic close safety, must OFF or ON."
#endif

#if ROOF_MOUNT_PARK_BEFORE_CLOSE != OFF && ROOF_MOUNT_PARK_BEFORE_CLOSE != ON
  #error "Configuration (Config.h): ROOF_MOUNT_PARK_BEFORE_CLOSE, OCS website ROOF automatic park mount on close safety must OFF or ON."
#endif

#if ROOF_MOUNT_PARK_BEFORE_CLOSE == ON && SERIAL_ONSTEP == OFF && ROOF_MOUNT_PARK_RELAY == OFF
  #error "Configuration (Config.h): ROOF_MOUNT_PARK_BEFORE_CLOSE, requires SERIAL_ONSTEP or ROOF_MOUNT_PARK_RELAY to initiate parking the mount."
#endif

#if (ROOF_MOUNT_PARK_RELAY < 1 || ROOF_MOUNT_PARK_RELAY > 18) && ROOF_MOUNT_PARK_RELAY != OFF
  #error "Configuration (Config.h): ROOF_MOUNT_PARK_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (ROOF_ACTUATE_SENSE < 1 || ROOF_ACTUATE_SENSE > 8) && ROOF_ACTUATE_SENSE != OFF
  #error "Configuration (Config.h): ROOF_ACTUATE_SENSE must be OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if (ROOF_MOUNT_PARK_RELAY > 0 && ROOF_MOUNT_PARK_RELAY < 19) && ROOF_INTERLOCK_SENSE == OFF
  #error "Configuration (Config.h): ROOF_INTERLOCK_SENSE must be a number between 1 and 8 (SENSE#) if ROOF_MOUNT_PARK_RELAY is used."
#endif

#if (ROOF_MOTOR_OPEN_RELAY < 1 || ROOF_MOTOR_OPEN_RELAY > 18) && ROOF_MOTOR_OPEN_RELAY != OFF
  #error "Configuration (Config.h): ROOF_MOTOR_OPEN_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (ROOF_MOTOR_CLOSE_RELAY < 1 || ROOF_MOTOR_CLOSE_RELAY > 18) && ROOF_MOTOR_CLOSE_RELAY != OFF
  #error "Configuration (Config.h): ROOF_MOTOR_CLOSE_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if ROOF_MOTOR_OPEN_RELAY != OFF && ROOF_MOTOR_OPEN_RELAY == ROOF_MOTOR_CLOSE_RELAY
  #if ROOF_MOTOR_RELAY_MOMENTARY != ON
    #error "Configuration (Config.h): ROOF_MOTOR_OPEN_RELAY and ROOF_MOTOR_CLOSE_RELAY on the same RELAY# is only allowed if ROOF_MOTOR_RELAY_MOMENTARY is used."
  #endif
#endif

#if ROOF == ON && (ROOF_MOTOR_OPEN_RELAY == OFF || ROOF_MOTOR_CLOSE_RELAY == OFF)
  #error "Configuration (Config.h): Roof control requires relays that either press button(s) on an automatic opener or operate a motor to move the roof."
#endif

#if (ROOF_MOTOR_OPEN_RELAY != OFF && ROOF_MOTOR_CLOSE_RELAY == OFF) || (ROOF_MOTOR_OPEN_RELAY == OFF && ROOF_MOTOR_CLOSE_RELAY != OFF)
  #error "Configuration (Config.h): Roof operation requires both ROOF_MOTOR_OPEN_RELAY and ROOF_MOTOR_CLOSE_RELAY (even if both are on the same RELAY.)"
#endif

#if (ROOF_POWER_RELAY < 1 || ROOF_POWER_RELAY > 18) && ROOF_POWER_RELAY != OFF
  #error "Configuration (Config.h): ROOF_POWER_RELAY must OFF or a number between 1 and 18 (RELAY#.)"
#endif

#if (ROOF_POWER_PWM_FREQUENCY<1 || ROOF_POWER_PWM_FREQUENCY>100) && ROOF_POWER_PWM_FREQUENCY != OFF
  #error "Configuration (Config.h): ROOF_POWER_PWM_FREQUENCY must be OFF or a number between 1 and 100 (Hz.)"
#endif

#if (ROOF_POWER_PWM_POWER<10 || ROOF_POWER_PWM_POWER>100) && ROOF_POWER_PWM_POWER != OFF
  #error "Configuration (Config.h): ROOF_POWER_PWM_POWER must be OFF or a number between 10 and 100 (%.)"
#endif

#if ROOF_POWER_PWM_SOFTSTART != OFF && ROOF_POWER_PWM_SOFTSTART != ON
  #error "Configuration (Config.h): ROOF_POWER_PWM_SOFTSTART must OFF or ON."
#endif

#if ROOF_POWER_PWM_FREQUENCY != OFF || ROOF_POWER_PWM_POWER != OFF || ROOF_POWER_PWM_SOFTSTART == ON
  #if ROOF_POWER_RELAY == OFF
    #error "Configuration (Config.h): Roof PWM and soft start require ROOF_POWER_RELAY."
  #endif
  #if ROOF_POWER_PWM_FREQUENCY == OFF || ROOF_POWER_PWM_POWER == OFF
    #error "Configuration (Config.h): Roof PWM and soft start require both ROOF_POWER_PWM_FREQUENCY and ROOF_POWER_PWM_POWER."
  #endif
  #if ROOF_MOTOR_RELAY_MOMENTARY == ON
    #error "Configuration (Config.h): Roof PWM and soft start require ROOF_MOTOR_RELAY_MOMENTARY OFF."
  #endif
#endif

#if (ROOF_INTERLOCK_SENSE < 1 || ROOF_INTERLOCK_SENSE > 8) && ROOF_INTERLOCK_SENSE != OFF
  #error "Configuration (Config.h): ROOF_SENSE_INTERLOCK must be OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if ROOF == ON && (ROOF_LIMIT_CLOSED_SENSE == OFF || ROOF_LIMIT_OPENED_SENSE == OFF)
  #error "Configuration (Config.h): Roof open and close limit sensors are both required if ROOF control is enabled."
#endif

#if (ROOF_LIMIT_CLOSED_SENSE < 1 || ROOF_LIMIT_CLOSED_SENSE > 8) && ROOF_LIMIT_CLOSED_SENSE != OFF
  #error "Configuration (Config.h): ROOF_SENSE_LIMIT_CLOSED must OFF or a number between 1 and 8 (SENSE#.)"
#endif

#if (ROOF_LIMIT_OPENED_SENSE < 1 || ROOF_LIMIT_OPENED_SENSE > 8) && ROOF_LIMIT_OPENED_SENSE != OFF
  #error "Configuration (Config.h): ROOF_SENSE_LIMIT_OPENED must OFF or a number between 1 and 8 (SENSE#.)"
#endif

// Roof limit inputs can be read by the relay timer ISR; GpioEx reads may use a bus.
#define ROOF_LIMIT_USES_GPIO_EX(channel) \
  (((channel) == 1 && SENSE1_PIN >= 0x200) || \
   ((channel) == 2 && SENSE2_PIN >= 0x200) || \
   ((channel) == 3 && SENSE3_PIN >= 0x200) || \
   ((channel) == 4 && SENSE4_PIN >= 0x200) || \
   ((channel) == 5 && SENSE5_PIN >= 0x200) || \
   ((channel) == 6 && SENSE6_PIN >= 0x200) || \
   ((channel) == 7 && SENSE7_PIN >= 0x200) || \
   ((channel) == 8 && SENSE8_PIN >= 0x200))

#if ROOF_LIMIT_USES_GPIO_EX(ROOF_LIMIT_CLOSED_SENSE)
  #error "Configuration (Config.h): ROOF_LIMIT_CLOSED_SENSE must select a native MCU pin, not a GpioEx pin."
#endif

#if ROOF_LIMIT_USES_GPIO_EX(ROOF_LIMIT_OPENED_SENSE)
  #error "Configuration (Config.h): ROOF_LIMIT_OPENED_SENSE must select a native MCU pin, not a GpioEx pin."
#endif

#undef ROOF_LIMIT_USES_GPIO_EX

#if ROOF_TIME_AVG < 10 || ROOF_TIME_AVG > 1200
  #error "Configuration (Config.h): ROOF_TIME_AVG must be a number between 10 and 1200 (seconds.)"
#endif

#if ROOF_TIME_TOL < 0 || ROOF_TIME_TOL > 120
  #error "Configuration (Config.h): ROOF_TIME_TOL must be a number between 0 and 120 (seconds.)"
#endif

#if ROOF_LIMIT_SENSE_FAIL_TIME < 1 || ROOF_LIMIT_SENSE_FAIL_TIME > 60
  #error "Configuration (Config.h): ROOF_LIMIT_SENSE_FAIL_TIME must be a number between 1 and 60 (seconds.)"
#endif

#if ROOF_MOUNT_PARK_TIMEOUT < 20 || ROOF_MOUNT_PARK_TIMEOUT > 480
  #error "Configuration (Config.h): ROOF_MOUNT_PARK_TIMEOUT must be a number between 20 and 480 (seconds.)"
#endif

#if DOME == ON && AXIS1_DRIVER_MODEL == OFF
  #error "Configuration (Config.h): DOME ON requires an AXIS1_DRIVER_MODEL setting."
#endif

#if DOME == ON && !defined(DOME_PRESENT)
  #error "Configuration (Config.h): DOME, OCS website dome control display enabled but not setup."
#endif

#if DOME_SHUTTER_LOCK != OFF && DOME_SHUTTER_LOCK != ON
  #error "Configuration (Config.h): DOME_SHUTTER_LOCK must be either ON or OFF."
#endif

#if AXIS1_DRIVER_MODEL != OFF && !defined(AXIS1_DRIVER_PRESENT) && !defined(AXIS1_SERVO_PRESENT)
  #error "Configuration (Config.h): AXIS1_DRIVER_MODEL is not supported by OCS; use a standalone step/dir driver, TMC2240, SERVO_PE, or SERVO_EE."
#endif

#ifdef AXIS1_SERVO_PRESENT
  #if AXIS1_ENCODER != AB && AXIS1_ENCODER != CW_CCW && AXIS1_ENCODER != PULSE_DIR && AXIS1_ENCODER != PULSE_ONLY && AXIS1_ENCODER != VIRTUAL && AXIS1_ENCODER != AS37_H39B_B && AXIS1_ENCODER != SERIAL_BRIDGE
    #error "Configuration (Config.h): AXIS1_ENCODER must select a supported encoder for this servo axis."
  #endif
  #if AXIS1_SERVO_FEEDBACK != PID && AXIS1_SERVO_FEEDBACK != DUAL_PID
    #error "Configuration (Config.h): AXIS1_SERVO_FEEDBACK must be PID or DUAL_PID (legacy FB_PID)."
  #endif
  #if AXIS1_SERVO_FLTR != OFF && AXIS1_SERVO_FLTR != KALMAN && AXIS1_SERVO_FLTR != ROLLING
    #error "Configuration (Config.h): AXIS1_SERVO_FLTR must be OFF, KALMAN, or ROLLING (legacy WINDOWING)."
  #endif
#endif

#if AXIS2_DRIVER_MODEL != OFF && !defined(AXIS2_DRIVER_PRESENT) && !defined(AXIS2_SERVO_PRESENT)
  #error "Configuration (Config.h): AXIS2_DRIVER_MODEL is not supported by OCS; use a standalone step/dir driver, TMC2240, SERVO_PE, or SERVO_EE."
#endif

#ifdef AXIS2_SERVO_PRESENT
  #if AXIS2_ENCODER != AB && AXIS2_ENCODER != CW_CCW && AXIS2_ENCODER != PULSE_DIR && AXIS2_ENCODER != PULSE_ONLY && AXIS2_ENCODER != VIRTUAL && AXIS2_ENCODER != AS37_H39B_B && AXIS2_ENCODER != SERIAL_BRIDGE
    #error "Configuration (Config.h): AXIS2_ENCODER must select a supported encoder for this servo axis."
  #endif
  #if AXIS2_SERVO_FEEDBACK != PID && AXIS2_SERVO_FEEDBACK != DUAL_PID
    #error "Configuration (Config.h): AXIS2_SERVO_FEEDBACK must be PID or DUAL_PID (legacy FB_PID)."
  #endif
  #if AXIS2_SERVO_FLTR != OFF && AXIS2_SERVO_FLTR != KALMAN && AXIS2_SERVO_FLTR != ROLLING
    #error "Configuration (Config.h): AXIS2_SERVO_FLTR must be OFF, KALMAN, or ROLLING (legacy WINDOWING)."
  #endif
#endif

#if ((defined(AXIS1_SERVO_PRESENT) && AXIS1_ENCODER == SERIAL_BRIDGE) || (defined(AXIS2_SERVO_PRESENT) && AXIS2_ENCODER == SERIAL_BRIDGE)) && !defined(SERIAL_ENCODER)
  #error "Configuration (Config.h): SERIAL_BRIDGE requires SERIAL_ENCODER to select a dedicated serial port."
#endif

#if AXIS1_DRIVER_STATUS != OFF && AXIS1_DRIVER_STATUS != ON && AXIS1_DRIVER_STATUS != HIGH && AXIS1_DRIVER_STATUS != LOW
  #error "Configuration (Config.h): AXIS1_DRIVER_STATUS must be either ON, OFF, HIGH or LOW."
#endif

#if AXIS1_REVERSE != OFF && AXIS1_REVERSE != ON
  #error "Configuration (Config.h): AXIS1_REVERSE must be either ON or OFF."
#endif

#if AXIS1_ENCODER != OFF && (AXIS1_ENCODER < ENC_FIRST || AXIS1_ENCODER > ENC_LAST)
  #error "Configuration (Config.h): AXIS1_ENCODER unknown encoder type."
#endif

#if AXIS1_DRIVER_MODEL == OFF && AXIS2_DRIVER_MODEL != OFF
  #error "Configuration (Config.h): Enabling AXIS2_DRIVER_MODEL requires an AXIS1_DRIVER_MODEL setting."
#endif

#if AXIS1_POWER_DOWN != OFF && AXIS1_POWER_DOWN != ON
  #error "Configuration (Config.h): AXIS1_POWER_DOWN must be either ON or OFF."
#endif

#if AXIS1_WRAP != OFF && AXIS1_WRAP != ON
  #error "Configuration (Config.h): AXIS1_WRAP must be either ON or OFF."
#endif

#if AXIS1_LIMIT_MIN < -360 || AXIS1_LIMIT_MIN > 0
  #error "Configuration (Config.h): AXIS1_LIMIT_MIN must be between -360 and 0."
#endif

#if AXIS1_LIMIT_MAX < 0 || AXIS1_LIMIT_MAX > 360
  #error "Configuration (Config.h): AXIS1_LIMIT_MAX must be between 0 and 360."
#endif

#if (AXIS1_SENSE_HOME) != OFF && (AXIS1_SENSE_HOME) < 0
  #error "Configuration (Config.h): Setting AXIS1_SENSE_HOME unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif

#if (AXIS1_SENSE_LIMIT_MIN) != OFF && (AXIS1_SENSE_LIMIT_MIN) < 0
  #error "Configuration (Config.h): Setting AXIS1_SENSE_LIMIT_MIN unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif

#if (AXIS1_SENSE_LIMIT_MAX) != OFF && (AXIS1_SENSE_LIMIT_MAX) < 0
  #error "Configuration (Config.h): Setting AXIS1_SENSE_LIMIT_MAX unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif

#if AXIS2_ENCODER != OFF && (AXIS2_ENCODER < ENC_FIRST || AXIS2_ENCODER > ENC_LAST)
  #error "Configuration (Config.h): AXIS2_ENCODER unknown encoder type."
#endif

#if AXIS2_POWER_DOWN != OFF && AXIS2_POWER_DOWN != ON
  #error "Configuration (Config.h): AXIS2_POWER_DOWN must be either ON or OFF."
#endif

#if AXIS2_LIMIT_MIN < 0 || AXIS2_LIMIT_MIN > 90
  #error "Configuration (Config.h): AXIS2_LIMIT_MIN must be between 0 and 90."
#endif

#if AXIS2_LIMIT_MAX < 0 || AXIS2_LIMIT_MAX > 90
  #error "Configuration (Config.h): AXIS2_LIMIT_MAX must be between 0 and 90."
#endif

#if AXIS2_LIMIT_MIN >= AXIS2_LIMIT_MAX 
  #error "Configuration (Config.h): AXIS2_LIMIT_MIN must be < AXIS2_LIMIT_MAX."
#endif

#if (AXIS2_SENSE_HOME) != OFF && (AXIS2_SENSE_HOME) < 0
  #error "Configuration (Config.h): Setting AXIS2_SENSE_HOME unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif

#if (AXIS2_SENSE_LIMIT_MIN) != OFF && (AXIS2_SENSE_LIMIT_MIN) < 0
  #error "Configuration (Config.h): Setting AXIS2_SENSE_LIMIT_MIN unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif

#if (AXIS2_SENSE_LIMIT_MAX) != OFF && (AXIS2_SENSE_LIMIT_MAX) < 0
  #error "Configuration (Config.h): Setting AXIS2_SENSE_LIMIT_MAX unknown, use OFF or HIGH/LOW and HYST() and/or THLD() as described in comments."
#endif
