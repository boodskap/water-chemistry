// What the water chemistry sensor works out: temperature, pH, conductivity and ORP from the measured
// voltages, and the calibration. It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace chem {

// ---------- Several looks at the same thing ----------

struct Look {
  float value = 0;  // the middle one
  bool steady = false;
};

// Takes the middle of an odd number of readings, so one stray does nothing. They are steady if the
// readings, without the lowest and the highest, lie within `within` of each other. Sorts the list.
inline Look middleOf(float* v, size_t count, float within) {
  Look look;
  if (count == 0) return look;
  for (size_t i = 1; i < count; i++) {
    const float x = v[i];
    size_t j = i;
    for (; j > 0 && v[j - 1] > x; j--) v[j] = v[j - 1];
    v[j] = x;
  }
  look.value = v[count / 2];
  const size_t cut = count >= 5 ? 1 : 0;
  look.steady = v[count - 1 - cut] - v[cut] <= within;
  return look;
}

// ---------- Temperature: 10 k at 25 C, B 3950, below 100 k ----------

constexpr float kNtcOhm = 10000, kNtcB = 3950, kNtcTopOhm = 100000;

// share: the part of the supply that is across the thermistor. NAN if it is no reading: a broken or
// shorted wire, or a temperature that liquid water does not have.
inline float ntcCelsius(float share) {
  if (!(share > 0.005f && share < 0.6f)) return NAN;
  const float ohm = kNtcTopOhm * share / (1 - share);
  const float c = 1 / (1 / 298.15f + logf(ohm / kNtcOhm) / kNtcB) - 273.15f;
  return c > -5 && c < 80 ? c : NAN;
}

// ---------- pH ----------

// Millivolts for one step of pH, of a perfect probe
inline float nernstMv(float celsius) { return 0.198416f * (celsius + 273.15f); }

struct PhCalibration {
  float neutralPh = 7, neutralMv = 0, neutralC = 25;  // the first point
  float slope = 1;                                    // how good the probe is, 1 = perfect
};

// What the probe gives at pH 7: 0 mV if it is new
inline float zeroMv(const PhCalibration& c, float slope) { return c.neutralMv - slope * nernstMv(c.neutralC) * (7 - c.neutralPh); }

inline float phOf(float mv, float celsius, const PhCalibration& c) { return 7 - (mv - zeroMv(c, c.slope)) / (c.slope * nernstMv(celsius)); }

inline bool phPlausible(float ph) { return ph >= 0 && ph <= 14; }

constexpr float kMostZeroMv = 60;                       // a probe further off than this is worn out
constexpr float kLeastSlope = 0.85f, kMostSlope = 1.05f;  // the usual limits

// Takes a buffer of about 7 as the first point, and one at least 2 away from it as the second one.
// Returns false, and changes nothing, if the probe's voltage is not believable for that buffer.
inline bool calibratePh(PhCalibration& c, float bufferPh, float mv, float celsius) {
  PhCalibration next = c;
  if (fabsf(bufferPh - 7) <= 0.5f) {
    next.neutralPh = bufferPh;
    next.neutralMv = mv;
    next.neutralC = celsius;
  } else {
    if (fabsf(bufferPh - c.neutralPh) < 2 || !phPlausible(bufferPh)) return false;
    // The two buffers may have different temperatures. At pH 7 it makes no difference.
    const float steps = nernstMv(celsius) * (7 - bufferPh) - nernstMv(c.neutralC) * (7 - c.neutralPh);
    next.slope = (mv - c.neutralMv) / steps;
    if (!(next.slope >= kLeastSlope && next.slope <= kMostSlope)) return false;
  }
  if (!(fabsf(zeroMv(next, next.slope)) <= kMostZeroMv)) return false;
  c = next;
  return true;
}

// ---------- Conductivity ----------

constexpr float kSeriesOhm = 1015;  // 1 k and about 15 ohm in the inverter

// share: the part of the square wave that is across the water
inline float waterOhm(float share) { return kSeriesOhm * share / (1 - share); }

constexpr float kLeastUs = 10, kMostUs = 20000;  // less: the probe is dry. More: shorted, or too salty for it

// In uS/cm at 25 C, as conductivity is always given. Water conducts about 2% more for each degree.
// cell is the probe's cell constant, per cm. NAN if there is no water at the probe, or a short.
inline float conductivity(float share, float celsius, float cell) {
  if (!(share > 0.02f && share < 0.9995f)) return NAN;
  const float us = cell * 1e6f / waterOhm(share) / (1 + 0.02f * (celsius - 25));
  return us >= kLeastUs && us <= kMostUs ? us : NAN;
}

// us: what the uncalibrated cell of 1 per cm gives. Probes of 0.6 to 1.6 are taken for a K = 1 probe.
inline bool calibrateCell(float& cell, float bufferUs, float us) {
  const float next = bufferUs / us;
  if (!(next >= 0.6f && next <= 1.6f)) return false;
  cell = next;
  return true;
}

// ---------- ORP ----------

inline bool orpPlausible(float mv) { return mv > -1000 && mv < 1400; }

constexpr float kMostOrpOffsetMv = 60;

inline bool calibrateOrp(float& offsetMv, float solutionMv, float mv) {
  const float next = solutionMv - mv;
  if (!(fabsf(next) <= kMostOrpOffsetMv)) return false;
  offsetMv = next;
  return true;
}

// The pH and the ORP probe have the same kind of reference inside. In the same water the two agree
// within some millivolts. If they don't, one is clogged, dry or used up, and neither can be trusted.
constexpr float kMostReferenceGapMv = 60;

inline bool referencesAgree(float gapMv) { return fabsf(gapMv) <= kMostReferenceGapMv; }

// ---------- A calibration acts once ----------

enum Calibrating : uint8_t { kNothingToDo, kForget, kTry };

// wanted is the setting, and done the last one that was dealt with.
inline Calibrating calibrating(int32_t wanted, int32_t done) { return wanted == done ? kNothingToDo : wanted == 0 ? kForget : kTry; }

}  // namespace chem
