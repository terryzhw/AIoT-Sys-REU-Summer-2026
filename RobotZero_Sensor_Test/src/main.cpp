#include <Arduino.h>
#include <SPI.h>
#include <wiring_private.h>
#include "TLx493D_inc.hpp"

using namespace ifx::tlx493d;

#define SerialMonitorInterface SerialUSB

// PORT register bitmasks
#define CS_IO8  PORT_PA06
#define CS_IO7  PORT_PA21
#define CS_IO6  PORT_PA20
#define CS_IO5  PORT_PA15

static const uint32_t CS_MASK[4] = { CS_IO8, CS_IO7, CS_IO6, CS_IO5 };

static inline void cs_assert(uint8_t i)  { PORT->Group[PORTA].OUTCLR.reg = CS_MASK[i]; }
static inline void cs_deassert(uint8_t i){ PORT->Group[PORTA].OUTSET.reg = CS_MASK[i]; }

// sercom1 isn't claimed by the board package, so it's free to use
SPIClassSAMD mySPI(&sercom1, 12, 13, 11, SPI_PAD_0_SCK_1, SERCOM_RX_PAD_3);

// CS is handled manually because the library's setSelectPin doesn't support shared-bus arbitration
TLx493D_P3I8 magSensor[4] = {
  TLx493D_P3I8(mySPI),
  TLx493D_P3I8(mySPI),
  TLx493D_P3I8(mySPI),
  TLx493D_P3I8(mySPI)
};

void setup() {
  SerialMonitorInterface.begin(9600);
  delay(2000);

  PORT->Group[PORTA].DIRSET.reg = CS_IO8 | CS_IO7 | CS_IO6 | CS_IO5;
  PORT->Group[PORTA].OUTSET.reg = CS_IO8 | CS_IO7 | CS_IO6 | CS_IO5;

  for (uint8_t i = 0; i < 4; i++) {
    cs_assert(i);
    magSensor[i].begin();
    cs_deassert(i);
  }

  // begin() may reconfigure SPI pins as GPIO, so reassign them to SERCOM
  pinPeripheral(11, PIO_SERCOM);
  pinPeripheral(12, PIO_SERCOM);
  pinPeripheral(13, PIO_SERCOM);

  SerialMonitorInterface.println("Ready.");
}

void loop() {
  for (uint8_t i = 0; i < 4; i++) {
    double x = 0, y = 0, z = 0, temp = 0;

    mySPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE2));
    cs_assert(i);
    bool ok = magSensor[i].getMagneticFieldAndTemperature(&x, &y, &z, &temp);
    cs_deassert(i);
    mySPI.endTransaction();

    SerialMonitorInterface.print("S");
    SerialMonitorInterface.print(i);
    SerialMonitorInterface.print(": ");

    if (ok) {
      SerialMonitorInterface.print("X:");  SerialMonitorInterface.print(x);
      SerialMonitorInterface.print(" Y:"); SerialMonitorInterface.print(y);
      SerialMonitorInterface.print(" Z:"); SerialMonitorInterface.print(z);
      SerialMonitorInterface.print(" T:"); SerialMonitorInterface.print(temp);

      bool magnetDetected = (sqrt(x*x + y*y + z*z) > 5.0);
      SerialMonitorInterface.print(" Magnet: ");
      SerialMonitorInterface.println(magnetDetected ? "DETECTED" : "none");
    } else {
      SerialMonitorInterface.println("Read error");
    }
  }

  delay(200);
}
