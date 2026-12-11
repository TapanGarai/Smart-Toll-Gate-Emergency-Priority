# Wiring Guide

## Arduino Uno connections

| Module | Pin | Arduino Uno |
|---|---|---|
| MFRC522 | SDA / SS | D4 through logic-level shifter |
| MFRC522 | SCK | D13 through logic-level shifter |
| MFRC522 | MOSI | D11 through logic-level shifter |
| MFRC522 | MISO | D12 |
| MFRC522 | RST | D5 through logic-level shifter |
| MFRC522 | 3.3V | 3.3V |
| MFRC522 | GND | GND |
| Servo | Signal | D6 |
| Servo | VCC | External regulated 5V |
| Servo | GND | Common GND |
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D8 |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |

## Electrical cautions
- MFRC522 is a 3.3V device. Do not connect its VCC to 5V.
- Use a proper logic-level shifter for Uno 5V outputs going to MFRC522 SCK, MOSI, SS, and RST pins.
- Power the servo from a separate regulated 5V supply sized for its stall current.
- Join the external servo supply ground to Arduino GND so the signal has a common reference.
- Keep wiring short and verify all connections before powering the circuit.

## Physical arrangement
Place the RFID reader where an authorised vehicle can present its registered tag. Place the HC-SR04 beyond the barrier in the lane so it detects the vehicle as it passes. Adjust the distance threshold in the firmware for the physical model. Do not use this single sensor as a real-world barrier safety device.
