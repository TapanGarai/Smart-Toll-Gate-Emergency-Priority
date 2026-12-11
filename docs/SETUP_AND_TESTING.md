# Setup and Testing

## Required software
1. Install Arduino IDE.
2. Install the MFRC522 library (MFRC522 by GithubCommunity) through Library Manager.
3. Servo and SPI are included with the Arduino AVR core.
4. Open SmartTollGateEmergencyPriority/SmartTollGateEmergencyPriority.ino and select Arduino Uno.

## Register RFID cards
1. Upload ReadRFID_UID/ReadRFID_UID.ino.
2. Open Serial Monitor at 9600 baud.
3. Present each emergency RFID card and record the UID bytes and UID length.
4. Replace AMBULANCE_UID, POLICE_UID, and FIRE_UID in the main sketch.
5. The supplied firmware expects 4-byte UIDs. Update AUTH_UID_LENGTH and arrays if the cards report a different size.
6. Upload the main sketch.

The supplied UIDs are placeholders. The project will not recognise your cards until you replace them.

## Test procedure
- Start with the servo barrier in a safe, unobstructed model setup.
- Confirm the servo moves to the closed position on startup.
- Present an unregistered card; the gate must remain closed.
- Present each registered emergency card; the gate should open.
- Move a test object through the sensor zone beyond the barrier.
- Confirm the gate closes only after the sensor detects the object and then reports a clear distance for 1.5 seconds.
- Disconnect or obstruct the sensor during a controlled bench test; a missing echo must not be interpreted as a clear passage.

## Security and safety
UID-only RFID matching can be cloned. It is suitable only for demonstrating the workflow. A real system needs secure cryptographic credentials, enrolment/revocation controls, redundant safety-rated vehicle detection, obstruction protection, manual override, emergency stop, backup power, and a certified barrier controller. This prototype is not intended for a live toll plaza or public road.
