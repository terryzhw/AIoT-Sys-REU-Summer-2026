// Drives DRV8834 motor controllers in DC mode for the RobotZero board.
// Each motor flaps by alternating polarity at a set frequency, with
// software PWM to scale voltage down from battery to target level.
#ifndef ROBOTZEROMOTOR_H
#define ROBOTZEROMOTOR_H

#include <Arduino.h>
#include <Wire.h>

// bypass Arduino's digitalWrite because it's too slow for software PWM
struct PortPin {
  uint8_t group;
  uint8_t bit;
};

void portpin_makeOutputLow(const PortPin &p);
void portpin_setHigh(const PortPin &p);
void portpin_setLow(const PortPin &p);

struct Flapper {
  const char *name;
  PortPin enbl;        // controls motor power via PWM
  PortPin phase;       // sets spin direction
  bool     running;
  bool     phaseState;
  uint32_t lastFlipUs;
  uint32_t halfPeriodUs;
  uint32_t pwmPeriodUs;

  void init();
  void start(uint32_t nowUs);
  void stop();
  void service(uint32_t nowUs, uint32_t pwmOnUs);
};

namespace RobotZeroMotor {

extern const PortPin PIN_CONFIG;
extern const PortPin PIN_NSLEEP;

extern Flapper RIGHT;
extern Flapper LEFT;

// Sets up I2C, current limit, GPIO, and wakes both drivers.
// Returns the PWM on-time you need to pass into Flapper::service().
uint32_t begin(uint8_t currentWiper, float frequencyHz,
               float driveVolts, float battVolts,
               uint32_t pwmPeriodUs = 400);

} // namespace RobotZeroMotor

#endif 
