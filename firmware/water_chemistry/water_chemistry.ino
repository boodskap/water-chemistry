// Solar water chemistry sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a pH, a conductivity, an ORP and a
// temperature probe. Four amplifiers that take almost no current stand between the pH and ORP probes
// and a 16-bit converter. The conductivity probe gets a short 2 kHz square wave, only while nothing
// else is measured. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor
// product shares.
#include "sensor_node.h"
#include "chem_math.h"

constexpr uint8_t PIN_WATER = D0;  // the voltage at the conductivity probe
                                   // Cut the XIAO's D0 pin: the radio board pulls it to 3V3
constexpr uint8_t PIN_SDA = D6, PIN_SCL = D7;
// While SDA stays high, the converters take no notice of SCL. So the same wire also makes the square
// wave: an inverter feeds the probe, HIGH while SCL is low.

// ---------- The two ADS1115 converters, on a two-wire bus of our own ----------
// A bus made by hand can't hang, whatever a wet or broken part does to the wires.

enum : uint8_t { kProbes = 0x48, kWarmth = 0x49 };
// Input pair and range, as in the converter's configuration register
constexpr uint16_t PH_INPUT = 0 << 12 | 4 << 9;         // glass against its reference, +-0.512 V
constexpr uint16_t ORP_INPUT = 3 << 12 | 2 << 9;        // platinum against its reference, +-2.048 V
constexpr uint16_t REFERENCES_INPUT = 2 << 12 | 4 << 9;  // one reference against the other, +-0.512 V
constexpr uint16_t NTC_INPUT = 4 << 12 | 2 << 9;        // thermistor against ground, +-2.048 V
constexpr uint16_t SUPPLY_INPUT = 5 << 12 | 1 << 9;     // 3V3 against ground, +-4.096 V

// What is kept of the calibration. It stands above the first function because the Arduino IDE needs it there.
struct Calibration {
  uint32_t version = 1;
  chem::PhCalibration ph;
  float cell = 1;        // cell constant of the conductivity probe
  float orpOffsetMv = 0;
  int32_t phDone = 0, usDone = 0, orpDone = 0;  // the settings that were dealt with
  uint32_t refused = 0;  // one bit for each that did not work
};
struct SavedCalibration {
  Calibration calibration;
  uint32_t check;
};

void pull(uint8_t pin) { digitalWrite(pin, LOW); pinMode(pin, OUTPUT); }
void release(uint8_t pin) { pinMode(pin, INPUT); }  // the resistor on the board pulls it up
void busWait() { delayMicroseconds(8); }

void busStart() {
  release(PIN_SDA);
  release(PIN_SCL);
  busWait();
  pull(PIN_SDA);
  busWait();
  pull(PIN_SCL);
}

void busStop() {
  pull(PIN_SDA);
  busWait();
  release(PIN_SCL);
  busWait();
  release(PIN_SDA);
  busWait();
}

bool busBit(bool out) {
  if (out) release(PIN_SDA);
  else pull(PIN_SDA);
  busWait();
  release(PIN_SCL);
  busWait();
  const bool in = digitalRead(PIN_SDA);
  pull(PIN_SCL);
  return in;
}

// Returns whether the other side said yes.
bool busWrite(uint8_t byte) {
  for (int bit = 7; bit >= 0; bit--) busBit(byte >> bit & 1);
  return !busBit(true);
}

uint8_t busRead(bool more) {
  uint8_t byte = 0;
  for (int i = 0; i < 8; i++) byte = byte << 1 | busBit(true);
  busBit(!more);
  return byte;
}

bool configure(uint8_t chip, uint16_t config) {
  busStart();
  const bool good = busWrite(chip << 1) && busWrite(1) && busWrite(config >> 8) && busWrite(config & 0xFF);
  busStop();
  return good;
}

// Millivolts of one input, a mean over 1/8 s. NAN if the converter does not answer or is off its range.
// It runs by itself for a while before it is read, so that the bus is quiet during the measurement.
float readMv(uint8_t chip, uint16_t input) {
  static const float RANGE_MV[] = {6144, 4096, 2048, 1024, 512, 256};
  constexpr uint16_t REST = 0x0103;  // one at a time, 8 a second, no alarm pin: this mode is also its sleep
  if (!configure(chip, input | (REST & ~0x0100))) return NAN;
  delay(450);
  busStart();
  bool good = busWrite(chip << 1) && busWrite(0);
  busStop();
  busStart();
  good = good && busWrite(chip << 1 | 1);
  int16_t raw = 0;
  if (good) {
    raw = busRead(true) << 8;
    raw |= busRead(false);
  }
  busStop();
  configure(chip, input | REST);
  if (!good || raw > 32700 || raw < -32700) return NAN;
  return raw * RANGE_MV[input >> 9 & 7] / 32768;
}

chem::Look lookAt(uint16_t input, float within) {
  float mv[5];
  for (float& v : mv) {
    v = readMv(kProbes, input);
    if (isnan(v)) return chem::Look();
  }
  return chem::middleOf(mv, 5, within);
}

// ---------- Conductivity ----------

constexpr uint32_t HALF_WAVE_US = 250, LOOK_AT_US = 110;  // the reading then falls about in the middle
constexpr int WAVES_FIRST = 100, WAVES = 64;
bool pinNotCut = false;

// The share of the square wave that is across the water, or NAN.
float waterShare() {
  analogReference(AR_DEFAULT);  // 3.6 V: more than the supply
  uint32_t supply = 0;
  for (int i = 0; i < 16; i++) supply += analogRead(PIN_WATER);
  // At rest the inverter holds this point at 0 V. More means that the radio board still pulls at it.
  const uint32_t rest = supply;
  supply = 0;
  for (int i = 0; i < 16; i++) supply += analogReadVDD();
  pinNotCut = rest > supply / 25;
  int32_t swing = 0;
  if (!pinNotCut) {
    // The first waves let the two capacitors settle. SDA stays high all the time.
    uint32_t edge = micros();
    for (int i = 0; i < WAVES_FIRST + WAVES; i++) {
      for (int high = 1; high >= 0; high--) {
        if (high) pull(PIN_SCL);
        else release(PIN_SCL);
        while (micros() - edge < LOOK_AT_US) {}
        const int32_t reading = analogRead(PIN_WATER);
        if (i >= WAVES_FIRST) swing += high ? reading : -reading;
        while (micros() - edge < HALF_WAVE_US) {}
        edge += HALF_WAVE_US;
      }
    }
  }
  analogReference(AR_INTERNAL_3_0);  // as sensor_node.h needs it
  if (pinNotCut || supply == 0) return NAN;
  return static_cast<float>(swing) / WAVES / (supply / 16.0f);
}

// ---------- Calibration, kept in the chip's flash ----------

constexpr const char* CALIBRATION_FILE = "/chemistry";
Calibration calibration;

uint32_t checkOf(const Calibration& c) {
  const uint8_t key[16] = {};
  return static_cast<uint32_t>(sensorlink::siphash24(key, reinterpret_cast<const uint8_t*>(&c), sizeof(c)));
}

void loadCalibration() {
  SavedCalibration saved;
  if (readFile(CALIBRATION_FILE, &saved, sizeof(saved)) && saved.calibration.version == 1 && saved.check == checkOf(saved.calibration)) calibration = saved.calibration;
}

void saveCalibration() {
  SavedCalibration saved;
  saved.calibration = calibration;
  saved.check = checkOf(saved.calibration);
  writeFile(CALIBRATION_FILE, &saved, sizeof(saved));
}

// Deals with one of the three settings. use() tries the calibration and says whether it was believable.
template <typename Use>
void calibrate(uint8_t code, int32_t& done, uint8_t bit, Use use) {
  const int32_t wanted = setting(code);
  const chem::Calibrating what = chem::calibrating(wanted, done);
  if (what == chem::kNothingToDo) return;
  const bool good = what == chem::kForget || use(wanted);
  if (good) calibration.refused &= ~(1UL << bit);
  else calibration.refused |= 1UL << bit;
  done = wanted;
  saveCalibration();
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  release(PIN_SDA);
  release(PIN_SCL);
  pinMode(PIN_WATER, INPUT);
}

void measure(sensorlink::Report& report, float) {
  static bool loaded = false;
  if (!loaded) loadCalibration();
  loaded = true;

  bool fault = false;
  const float supplyMv = readMv(kWarmth, SUPPLY_INPUT);
  const float measuredC = chem::ntcCelsius(readMv(kWarmth, NTC_INPUT) / supplyMv);
  const bool haveC = !isnan(measuredC);
  const float celsius = haveC ? measuredC : 25;

  // The order matters: the square wave comes last, so it can't disturb the others.
  bool agree = true;
  if (HAS_PH && HAS_ORP) {
    const chem::Look gap = lookAt(REFERENCES_INPUT, 20);
    agree = gap.steady && chem::referencesAgree(gap.value);
  }

  if (HAS_PH) {
    const chem::Look mv = lookAt(PH_INPUT, 6);  // a tenth of a pH
    calibrate(sensorlink::kCalibratePh, calibration.phDone, 0, [&](int32_t wanted) {
      return haveC && mv.steady && chem::calibratePh(calibration.ph, wanted / 100.0f, mv.value, celsius);
    });
    const float ph = chem::phOf(mv.value, celsius, calibration.ph);
    if (haveC && agree && mv.steady && chem::phPlausible(ph)) report.values.add(sensorlink::kPh, lroundf(ph * 100));
    else fault = true;
  }

  if (HAS_ORP) {
    const chem::Look mv = lookAt(ORP_INPUT, 15);
    calibrate(sensorlink::kCalibrateOrpMv, calibration.orpDone, 2, [&](int32_t wanted) {
      return mv.steady && chem::calibrateOrp(calibration.orpOffsetMv, wanted, mv.value);
    });
    const float orp = mv.value + calibration.orpOffsetMv;
    if (agree && mv.steady && chem::orpPlausible(orp)) report.values.add(sensorlink::kOrp, lroundf(orp));
    else fault = true;
  }

  if (HAS_CONDUCTIVITY) {
    const float raw = chem::conductivity(waterShare(), celsius, 1);
    calibrate(sensorlink::kCalibrateUsCm, calibration.usDone, 1, [&](int32_t wanted) {
      return haveC && !isnan(raw) && chem::calibrateCell(calibration.cell, wanted, raw);
    });
    if (haveC && !isnan(raw)) report.values.add(sensorlink::kConductivity, lroundf(raw * calibration.cell));
    else fault = true;
  }

  if (haveC) report.values.add(sensorlink::kTemperature, lroundf(measuredC * 10));
  else fault = true;
  report.values.add(sensorlink::kSensorFault, fault || calibration.refused != 0);
  if (Serial) Serial.printf("fault %d, refused %lu, D0 not cut %d\n", fault, static_cast<unsigned long>(calibration.refused), pinNotCut);
}

void setup() { beginNode(); }
void loop() { runNode(); }
