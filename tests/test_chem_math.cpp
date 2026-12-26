// Tests what the water chemistry sensor works out, on a computer.
#include "../firmware/water_chemistry/chem_math.h"
#include <stdio.h>

static int failures = 0;
#define CHECK(ok) \
  do { \
    if (!(ok)) { \
      printf("FAILED, line %d: %s\n", __LINE__, #ok); \
      failures++; \
    } \
  } while (0)

static bool near(float a, float b, float within) { return fabsf(a - b) <= within; }

// Follows the current through 1015 ohm, two 10 uF capacitors and the water, wave by wave, and gives the
// share that the firmware would work out from its two looks in each wave.
static float simulatedShare(double waterOhm, double farads) {
  const double vdd = 3.3, series = chem::kSeriesOhm, dt = 1e-6;
  double v1 = 0, v2 = 0, sum = 0;
  for (int wave = 0; wave < 164; wave++) {
    for (int half = 0; half < 2; half++) {
      const double drive = half == 0 ? vdd : 0;
      for (int us = 0; us < 250; us++) {
        const double current = (drive - v1 - v2) / (series + waterOhm);
        if (us == 120 && wave >= 100) sum += (half == 0 ? 1 : -1) * (drive - current * series);
        v1 += current * dt / farads;
        v2 += current * dt / farads;
      }
    }
  }
  return static_cast<float>(sum / 64 / vdd);
}

int main() {
  using namespace chem;

  // The middle one
  float v[5] = {5, 100, 4, 6, 5};
  Look look = middleOf(v, 5, 2);
  CHECK(look.value == 5 && look.steady);
  float w[5] = {1, 9, 5, 2, 8};
  look = middleOf(w, 5, 2);
  CHECK(look.value == 5 && !look.steady);
  CHECK(!middleOf(w, 0, 2).steady);

  // Temperature
  CHECK(near(ntcCelsius(10000.0f / 110000), 25, 0.01f));
  CHECK(near(ntcCelsius(32650.0f / 132650), 0, 1.0f));   // 0 C is about 32.65 k
  CHECK(near(ntcCelsius(3603.0f / 103603), 50, 1.0f));   // 50 C is about 3.6 k
  CHECK(isnan(ntcCelsius(1)) && isnan(ntcCelsius(0)) && isnan(ntcCelsius(NAN)));

  // pH with a perfect probe
  CHECK(near(nernstMv(25), 59.16f, 0.01f));
  PhCalibration c;
  CHECK(near(phOf(0, 25, c), 7, 0.001f));
  CHECK(near(phOf(177.48f, 25, c), 4, 0.01f));
  CHECK(near(phOf(-177.48f, 25, c), 10, 0.01f));
  CHECK(phOf(177.48f, 35, c) > 4.05f);  // a warmer probe gives more for each step

  // A used probe, 20 mV off, with 92% of the slope, calibrated at two temperatures
  auto probe = [](float ph, float t) { return 20 + 0.92f * nernstMv(t) * (7 - ph); };
  CHECK(calibratePh(c, 6.86f, probe(6.86f, 25), 25));
  CHECK(calibratePh(c, 4.01f, probe(4.01f, 30), 30));
  CHECK(near(c.slope, 0.92f, 0.001f));
  for (float ph = 3; ph < 11; ph += 0.5f) CHECK(near(phOf(probe(ph, 18), 18, c), ph, 0.01f));
  CHECK(calibratePh(c, 9.18f, probe(9.18f, 20), 20));
  CHECK(near(c.slope, 0.92f, 0.001f));

  // What is refused changes nothing
  const PhCalibration before = c;
  CHECK(!calibratePh(c, 7, 90, 25));       // too far off
  CHECK(!calibratePh(c, 4, 20, 25));       // the probe gives the same in every buffer: broken glass
  CHECK(!calibratePh(c, 4, 260, 25));      // too steep
  CHECK(!calibratePh(c, 8, -40, 25));      // too near the first buffer
  CHECK(!calibratePh(c, 4, NAN, 25));
  CHECK(!calibratePh(c, 7, NAN, 25));
  CHECK(c.slope == before.slope && c.neutralMv == before.neutralMv && c.neutralPh == before.neutralPh);
  CHECK(!phPlausible(NAN) && !phPlausible(-0.5f) && !phPlausible(14.5f) && phPlausible(7));

  // Conductivity: the sum, then the whole circuit wave by wave. 85% of 10 uF is left at 3 V.
  CHECK(near(conductivity(1000 / (1000 + kSeriesOhm), 25, 1), 1000, 1));
  CHECK(near(conductivity(1000 / (1000 + kSeriesOhm), 35, 1), 833, 1));
  const double ohms[] = {50000, 10000, 2000, 708, 200, 100};
  for (double ohm : ohms) {
    const float us = conductivity(simulatedShare(ohm, 8.5e-6), 25, 1);
    printf("water of %6.0f uS/cm is read as %6.0f\n", 1e6 / ohm, us);
    CHECK(fabs(us * ohm / 1e6 - 1) < 0.03);
  }
  CHECK(isnan(conductivity(1, 25, 1)));       // dry
  CHECK(isnan(conductivity(0.9999f, 25, 1)));
  CHECK(isnan(conductivity(0, 25, 1)));       // shorted
  CHECK(isnan(conductivity(NAN, 25, 1)));
  float cell = 1;
  CHECK(calibrateCell(cell, 1413, 1300) && near(cell, 1.087f, 0.001f));
  CHECK(!calibrateCell(cell, 1413, 300) && !calibrateCell(cell, 1413, NAN) && near(cell, 1.087f, 0.001f));

  // ORP
  float offset = 0;
  CHECK(calibrateOrp(offset, 470, 455) && offset == 15);
  CHECK(!calibrateOrp(offset, 470, 200) && !calibrateOrp(offset, 470, NAN) && offset == 15);
  CHECK(orpPlausible(700) && !orpPlausible(1900) && !orpPlausible(NAN));
  CHECK(referencesAgree(-20) && !referencesAgree(150) && !referencesAgree(NAN));

  // A calibration acts once
  CHECK(calibrating(0, 0) == kNothingToDo);
  CHECK(calibrating(700, 0) == kTry);
  CHECK(calibrating(700, 700) == kNothingToDo);
  CHECK(calibrating(400, 700) == kTry);
  CHECK(calibrating(0, 700) == kForget);

  printf(failures ? "%d checks failed\n" : "All checks passed\n", failures);
  return failures != 0;
}
