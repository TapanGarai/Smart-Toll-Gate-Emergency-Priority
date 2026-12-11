# Smart Toll Gate with Emergency Vehicle Priority

An Arduino-based toll barrier prototype that opens automatically only for authorized emergency vehicles using RFID identification.

## Project objective

Give priority access to registered:
- Ambulances
- Police vehicles
- Fire brigade vehicles

Ordinary or unregistered vehicles do not open the barrier automatically.

## How it works

1. An emergency vehicle presents its registered RFID tag to the MFRC522 reader.
2. The Arduino checks the tag UID against the authorized UID list in the sketch.
3. If the UID matches, the servo raises the barrier.
4. An HC-SR04 ultrasonic sensor placed beyond the barrier detects the vehicle passing.
5. Once the vehicle has passed and the sensor area remains clear for 1.5 seconds, the barrier closes.
6. Unknown tags are rejected and the barrier remains closed.

## Hardware

- Arduino Uno
- MFRC522 RFID reader and RFID tags/cards
- Servo motor (barrier model)
- HC-SR04 ultrasonic sensor
- Regulated external 5 V supply for the servo
- Jumper wires and breadboard
- Optional 16x2 I2C LCD for status display

## Repository files

- `arduino/Smart_Toll_Gate_Emergency_Priority/Smart_Toll_Gate_Emergency_Priority.ino` — main controller sketch
- `arduino/Read_RFID_UID/Read_RFID_UID.ino` — helper sketch to read each RFID tag UID
- `docs/WIRING.md` — pin connections and power notes
- `docs/SETUP_AND_TESTING.md` — library installation, configuration, and test procedure

## Quick start

1. Install the **MFRC522** library by GithubCommunity in the Arduino IDE Library Manager.
2. Open and upload the RFID UID reader sketch. Scan each emergency tag and note its UID in the Serial Monitor.
3. Replace the example UID values in the main sketch with your own tag UIDs.
4. Upload the main sketch to the Arduino Uno.
5. Test with the barrier model before attempting any physical installation.

## Important safety and security limitations

This is an educational prototype, not a certified road-toll or life-safety system. A basic RFID UID comparison can be cloned and must not be treated as secure vehicle authentication. Real deployment requires cryptographically authenticated credentials, tamper resistance, redundant vehicle-presence and obstruction sensors, manual override, fail-safe barrier mechanics, monitoring, and compliance with applicable road-safety regulations.

The servo barrier must be mechanically lightweight. Keep the barrier open if the passage sensor cannot reliably confirm that the vehicle has cleared; do not close onto a vehicle. The example code does not implement a production-grade safety controller.

## License

No license has been added yet.