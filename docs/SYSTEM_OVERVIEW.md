# System Overview

## Objective
Give priority passage to authorised emergency vehicles at a toll barrier. This educational prototype uses RFID card identification rather than identifying vehicle type from appearance.

## Functional flow
1. The controller waits for an RFID card.
2. It compares the card UID with registered ambulance, police, and fire brigade UIDs.
3. If a match is found, the servo raises the barrier.
4. The ultrasonic sensor, mounted beyond the barrier, detects the vehicle entering/passing through the lane.
5. After the vehicle is detected and the sensor reports a clear path continuously for the configured confirmation period, the controller lowers the barrier.
6. An unknown UID is rejected and does not open the barrier.

## Block diagram

    Emergency vehicle RFID card
                |
                v
           MFRC522 reader
                |
                v
            Arduino Uno <------ HC-SR04 passage sensor
                |
                v
             Servo motor
                |
                v
            Toll barrier

## Important limitations
- RFID UID matching is a classroom demonstration, not strong authentication. UIDs can be copied.
- The current program supports 4-byte UIDs. Adapt the arrays and length check for other UID sizes.
- The HC-SR04 is not a safety-rated vehicle detector. Weather, angle, surface shape, and sensor placement can affect readings.
- No network, cloud dashboard, GPS, or live emergency-service verification is implemented.
- There is no automatic timeout that closes the barrier if a vehicle never passes. This avoids unexpectedly closing on a vehicle, but means an operator must handle a stalled/open barrier in the demo.
- A production toll installation requires certified barrier equipment, redundant presence/obstruction sensors, manual override, emergency stop, secure credential management, backup power, and a documented risk assessment.
