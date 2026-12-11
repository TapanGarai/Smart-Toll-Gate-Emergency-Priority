# Smart Toll Gate with Emergency Vehicle Priority

An Arduino-based prototype that opens a toll barrier only when an authorised emergency vehicle RFID card is presented. It recognises registered cards for ambulance, police, and fire brigade. Ordinary or unregistered vehicles do not open the barrier automatically.

## How it works

1. An emergency vehicle presents its registered RFID tag to the MFRC522 reader.
2. The Arduino checks the tag UID against the authorised UID list in the sketch.
3. If the UID matches, the servo raises the barrier.
4. An HC-SR04 ultrasonic sensor placed beyond the barrier detects the vehicle passing.
5. Once a vehicle has been detected and the sensor area remains clear for 1.5 seconds, the barrier closes.
6. Unknown tags are rejected and the barrier remains closed.

## Hardware

- Arduino Uno
- MFRC522 RFID reader and RFID cards/tags
- Servo motor (barrier model)
- HC-SR04 ultrasonic sensor
- Regulated external 5V servo supply
- Jumper wires and breadboard
- Logic-level shifter for MFRC522 signal lines

## Repository structure

- `SmartTollGateEmergencyPriority/SmartTollGateEmergencyPriority.ino` — main controller firmware
- `ReadRFID_UID/ReadRFID_UID.ino` — helper sketch to read RFID card UIDs
- `docs/WIRING.md` — pin connections and power notes
- `docs/SETUP_AND_TESTING.md` — library installation, UID setup, and testing
- `docs/SYSTEM_OVERVIEW.md` — system workflow and limitations

## Quick start

1. Install Arduino IDE.
2. Install the MFRC522 library (MFRC522 by GithubCommunity) through Library Manager.
3. Open `ReadRFID_UID/ReadRFID_UID.ino`, upload it, and open Serial Monitor at 9600 baud.
4. Scan the ambulance, police, and fire brigade cards. Copy their UID bytes.
5. Replace the example UID arrays in `SmartTollGateEmergencyPriority/SmartTollGateEmergencyPriority.ino`. The supplied code expects 4-byte UIDs; adapt the length and arrays if your cards differ.
6. Wire the modules as described in `docs/WIRING.md`, then upload the main sketch.

## Electrical warnings

MFRC522 is a 3.3V device. Do not connect its VCC to 5V. Use a suitable logic-level shifter for Arduino Uno 5V outputs going to MFRC522 SCK, MOSI, SS, and RST. Power the servo from a separate regulated 5V supply and connect its ground to Arduino GND.

## Safety and security limitations

This is an educational prototype, not a certified road-toll or life-safety system. Basic RFID UID comparison can be cloned and must not be treated as secure vehicle authentication. A real deployment requires cryptographically authenticated credentials, redundant safety-rated vehicle-presence and obstruction sensors, manual override, fail-safe barrier mechanics, monitoring, and compliance with applicable safety regulations.

The ultrasonic sensor is not a safety-rated vehicle detector. Keep the prototype on a controlled bench/model setup. The firmware does not implement a production-grade safety controller or a timeout for a vehicle that never passes.

## License

No license has been added yet.
