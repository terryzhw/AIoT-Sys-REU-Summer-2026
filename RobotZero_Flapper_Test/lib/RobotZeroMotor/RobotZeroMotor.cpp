#include "RobotZeroMotor.h"

void portpin_makeOutputLow(const PortPin &p) {
  PORT->Group[p.group].OUTCLR.reg = 1ul << p.bit;
  PORT->Group[p.group].DIRSET.reg = 1ul << p.bit;
  PORT->Group[p.group].PINCFG[p.bit].reg = 0; // disable peripheral mux so this stays a plain GPIO
}
void portpin_setHigh(const PortPin &p) {
  PORT->Group[p.group].OUTSET.reg = 1ul << p.bit;
}
void portpin_setLow(const PortPin &p) {
  PORT->Group[p.group].OUTCLR.reg = 1ul << p.bit;
}

void Flapper::init() {
  portpin_makeOutputLow(enbl);
  portpin_makeOutputLow(phase);
  running = false;
  phaseState = false;
}

void Flapper::start(uint32_t nowUs) {
  lastFlipUs = nowUs;
  phaseState = false;
  portpin_setLow(phase);
  running = true;
}

void Flapper::stop() {
  running = false;
  portpin_setLow(enbl);
  portpin_setLow(phase);
}

void Flapper::service(uint32_t nowUs, uint32_t pwmOnUs) {
  if (!running) return;

  // flip direction each half-cycle to create the flapping motion
  if ((uint32_t)(nowUs - lastFlipUs) >= halfPeriodUs) {
    lastFlipUs += halfPeriodUs;   // accumulate instead of assigning to avoid timing drift
    phaseState = !phaseState;
    if (phaseState) portpin_setHigh(phase); else portpin_setLow(phase);
  }

  // duty-cycle the enable pin so average voltage matches the target, not full battery
  if (pwmOnUs >= pwmPeriodUs || (nowUs % pwmPeriodUs) < pwmOnUs) {
    portpin_setHigh(enbl);
  } else {
    portpin_setLow(enbl);
  }
}

namespace RobotZeroMotor {

// pin mappings match the RobotZero Rev 4 schematic
const PortPin PIN_CONFIG  = {1, 23}; // PB23 — must stay LOW for DC (phase/enable) mode
const PortPin PIN_NSLEEP  = {0, 27}; // PA27 — shared wake line for both DRV8834s

// enbl/phase pins double as SWD lines, so JTAG debugging won't work while motors are active
Flapper RIGHT = { "right", {0, 31}, {1, 22}, false, false, 0, 0, 0 };
Flapper LEFT  = { "left",  {0, 30}, {0, 28}, false, false, 0, 0, 0 };

static const uint8_t MCP4018_ADDR = 0x2F;

static void setCurrentLimit(uint8_t wiper) {
  if (wiper > 127) wiper = 127;
  Wire.beginTransmission(MCP4018_ADDR);
  Wire.write(wiper);
  Wire.endTransmission();
}

uint32_t begin(uint8_t currentWiper, float frequencyHz,
               float driveVolts, float battVolts,
               uint32_t pwmPeriodUs) {
  Wire.begin();
  setCurrentLimit(currentWiper);

  uint32_t halfPeriodUs = (uint32_t)(1000000.0f / (2.0f * frequencyHz) + 0.5f);

  RIGHT.halfPeriodUs = halfPeriodUs;
  RIGHT.pwmPeriodUs  = pwmPeriodUs;
  LEFT.halfPeriodUs  = halfPeriodUs;
  LEFT.pwmPeriodUs   = pwmPeriodUs;

  // order matters: CONFIG must be latched before nSLEEP goes high
  portpin_makeOutputLow(PIN_CONFIG);
  RIGHT.init();
  LEFT.init();
  portpin_makeOutputLow(PIN_NSLEEP);
  delayMicroseconds(50);              // let CONFIG settle before waking
  portpin_setHigh(PIN_NSLEEP);
  delay(2);                           // DRV8834 needs ~1 ms to wake (datasheet)

  float duty = driveVolts / battVolts;
  if (duty > 1.0f) duty = 1.0f;
  return (uint32_t)(duty * (float)pwmPeriodUs + 0.5f);
}

} // namespace RobotZeroMotor
