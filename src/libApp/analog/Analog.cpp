// -----------------------------------------------------------------------------------------------------------------
// Handle analog inputs
#include "Analog.h"
#include "../../lib/analog/Analog.h"

Analog::Analog() {
  for (int i = 0; i < ANALOG_MAX; i++) sct013Offset[i] = HAL_VCC/2.0F;
}

float Analog::read(int aSense) {
  if (aSense < 1 || aSense > 16) return NAN;
  if (pins[aSense - 1] != OFF) {
    return analog.readV(pins[aSense - 1])/HAL_VCC;
  } else return NAN;
}

// based on code from https://github.com/openenergymonitor/EmonLib
float Analog::readSct013(int aSense, float freqHz, float sensitivity) {
  const int samples = 128;

  // Spread the samples over one mains cycle, including ADC and processing time.
  const uint32_t cycleTimeUs = 1000000.0/freqHz;

  if (aSense < 1 || aSense > 16) return NAN;
  if (pins[aSense - 1] == OFF) return NAN;
  int pin = pins[aSense - 1];
  float &offsetI = sct013Offset[aSense - 1];

  float sumI = 0.0F;
  const uint32_t startTimeUs = micros();

  for (unsigned int n = 0; n < samples; n++) {
    // get the analog reading in volts
    float sampleI = analog.readV(pin);

    // Keep the DC offset filter time constant at roughly one mains cycle.
    offsetI = (offsetI + (sampleI - offsetI)/samples);
    // then subtract and the signal is now centered on 0 volts
    float filteredI = sampleI - offsetI;

    // root-mean-square
    sumI += filteredI*filteredI;

    // Wait only for the time remaining before the next sample deadline.
    const uint32_t deadlineUs = (n + 1)*cycleTimeUs/samples;
    while ((uint32_t)(micros() - startTimeUs) < deadlineUs) { }
  }

  return sensitivity*sqrt(sumI/samples);
}

Analog analogInputs;
