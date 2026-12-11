# Smart Toll Gate with Emergency Priority

This is an Arduino project that opens a model toll gate for authorised emergency vehicles only.

It can recognise RFID cards for:
- Ambulance
- Police
- Fire brigade

Normal vehicles and unknown RFID cards cannot open the gate.

## How it works

1. Scan an RFID card.
2. Arduino checks whether the card is authorised.
3. If it is authorised, the servo motor opens the gate.
4. The ultrasonic sensor detects when the vehicle passes.
5. After the sensor area is clear for 1.5 seconds, the gate closes.
6. If the card is not authorised, the gate stays closed.

## Components needed

- Arduino Uno
- MFRC522 RFID reader
- RFID cards or tags
- Servo motor
- HC-SR04 ultrasonic sensor
- Jumper wires and breadboard
- Separate regulated 5V power supply for the servo
- Logic-level shifter for the RFID signal lines

## Files in this project

- `SmartTollGateEmergencyPriority/SmartTollGateEmergencyPriority.ino` — main Arduino code
- `ReadRFID_UID/ReadRFID_UID.ino` — code to read RFID card IDs
- `docs/WIRING.md` — wiring details
- `docs/SETUP_AND_TESTING.md` — setup and testing steps
- `docs/SYSTEM_OVERVIEW.md` — how the system works

## How to set it up

1. Install the Arduino IDE.
2. Install the **MFRC522** library from the Arduino Library Manager.
3. Open and upload `ReadRFID_UID/ReadRFID_UID.ino`.
4. Open the Serial Monitor at **9600 baud** and scan each RFID card.
5. Copy the card IDs and add them to the authorised UID list in the main sketch.
6. Connect the components by following `docs/WIRING.md`.
7. Open and upload `SmartTollGateEmergencyPriority/SmartTollGateEmergencyPriority.ino`.

The main code currently expects 4-byte card IDs. If your card has a different ID length, update the code to match it.

## Important wiring notes

- Connect the MFRC522 to **3.3V**, not 5V.
- Use a logic-level shifter for the Arduino Uno signals going to the MFRC522.
- Power the servo using a separate regulated 5V supply.
- Connect the external supply's GND to Arduino GND.

Check `docs/WIRING.md` before connecting the circuit.

## Safety note

This is a small educational model, not a real toll-gate safety system. RFID card IDs can be copied, and the ultrasonic sensor is not a safety-rated vehicle detector. Do not use this project to control a real road barrier.

## License

No license has been added yet.
