// Motors run off VBATT, not USB power — won't do anything without a battery.

#include <Arduino.h>
#include <RobotZeroMotor.h>

// Tuned to match the original toy's flapping behavior
static const float    FLAP_HZ       = 11.45f;
static const float    DRIVE_VOLTS   = 3.0f;
static const float    VBATT_VOLTS   = 4.0f;
static const uint8_t  CURRENT_WIPER = 4;      // caps at ~126 mA to avoid overheating
static const uint32_t PWM_PERIOD_US = 400;

static uint32_t pwmOnUs;
static String   cmdBuf;

static void handleCommand(String cmd) {
  cmd.trim();
  cmd.toLowerCase();
  const uint32_t now = micros();

  if      (cmd == "rs") { RobotZeroMotor::RIGHT.start(now); }
  else if (cmd == "rn")  { RobotZeroMotor::RIGHT.stop();     }
  else if (cmd == "ls")  { RobotZeroMotor::LEFT.start(now);  }
  else if (cmd == "ln")   { RobotZeroMotor::LEFT.stop();      }
  else if (cmd == "start")       { RobotZeroMotor::RIGHT.start(now); RobotZeroMotor::LEFT.start(now); }
  else if (cmd == "stop")        { RobotZeroMotor::RIGHT.stop();     RobotZeroMotor::LEFT.stop();     }
  else if (cmd.length() > 0) {
    SerialUSB.print("Unknown command: ");
    SerialUSB.println(cmd);
    SerialUSB.println("Use: rs rn ls ln start stop");
    return;
  } else {
    return;
  }

  SerialUSB.print("right="); SerialUSB.print(RobotZeroMotor::RIGHT.running ? "ON" : "off");
  SerialUSB.print(" left="); SerialUSB.println(RobotZeroMotor::LEFT.running ? "ON" : "off");
}

void setup() {
  pwmOnUs = RobotZeroMotor::begin(CURRENT_WIPER, FLAP_HZ,
                                   DRIVE_VOLTS, VBATT_VOLTS,
                                   PWM_PERIOD_US);

  SerialUSB.begin(115200);
  while (!SerialUSB);
  SerialUSB.println("Flapper ready. Commands:");
  SerialUSB.println("  right_start right_stop left_start left_stop start stop");
}

void loop() {
  while (SerialUSB.available()) {
    char c = SerialUSB.read();
    if (c == '\n' || c == '\r') {
      handleCommand(cmdBuf);
      cmdBuf = "";
    } else {
      cmdBuf += c;
    }
  }

  const uint32_t now = micros();
  RobotZeroMotor::RIGHT.service(now, pwmOnUs);
  RobotZeroMotor::LEFT.service(now, pwmOnUs);
}
