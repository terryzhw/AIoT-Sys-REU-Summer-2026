# Autonomous Magnetotactic Underwater Microrobot

Firmware, driver library, and PCB design files for a compact (<10 cm) autonomous underwater robot that uses magnetic Hall sensors to locate a wireless power station and electromagnetic flappers for locomotion. Built on the TinyCircuits RobotZero (SAMD21).

## Repository Structure

- **RobotZero_Flapper_Test/** — Flapper motor control test firmware. Drives two DRV8834 motor drivers as DC flappers with serial command interface.
- **RobotZero_Sensor_Test/** — Magnetic sensor test firmware. Reads four Infineon TLx493D-P3I8 3D Hall sensors over SPI and reports field magnitude.
- **sensor_shield/** — KiCad project for a 20 mm x 20 mm custom PCB shield with four Hall sensors and a JST connector for wireless power input.

## Hardware

- [TinyCircuits RobotZero](https://tinycircuits.com/products/robotzero) (ASM2027 Rev 4) — SAMD21G18A with two DRV8834 motor drivers and LiPo charge management
- Infineon TLx493D-P3I8 3D magnetic Hall sensors (x4)
- Custom electromagnetic flappers (42 AWG orthocyclic coil, ~270 turns)
- Wireless power receiver (5V, 500 mA inductive)

## Building

Requires [PlatformIO](https://platformio.org/). The RobotZero has no stock board definition; the Arduino Zero (native USB) is used instead.

```
cd RobotZero_Flapper_Test && pio run -t upload
cd RobotZero_Sensor_Test && pio run -t upload
```

If upload doesn't trigger automatically, hold the boot button while switching power on to reset.

## Acknowledgments

This work was conducted as part of the [AIoT-Sys REU](https://ics.uci.edu/~aiotsys/) program at UC Irvine, Summer 2026.

- **Faculty Mentor:** Professor Camilo Velez Cuervo
- **Graduate Mentor:** Naji Tarabay
- **REU Participant:** Terrance Wong (Electrical Engineering, UC San Diego)

## License

[MIT](LICENSE)
