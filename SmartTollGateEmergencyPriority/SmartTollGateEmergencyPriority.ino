/*
  Smart Toll Gate - Emergency Vehicle Priority
  Board: Arduino Uno; MFRC522 RFID; HC-SR04; servo motor.

  Replace example UIDs with your own scanned card UIDs.
  MFRC522 is 3.3V only. Use level shifting on Uno outputs SCK, MOSI,
  SS and RST. Power servo from a separate regulated 5V supply;
  connect its ground to Arduino GND.
  Educational prototype only - not a certified road safety system.
*/
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define RFID_SS_PIN 4
#define RFID_RST_PIN 5
#define SERVO_PIN 6
#define TRIG_PIN 9
#define ECHO_PIN 8

const int GATE_CLOSED_ANGLE = 0;
const int GATE_OPEN_ANGLE = 90;
const int VEHICLE_DISTANCE_CM = 18;
const unsigned long CLEAR_CONFIRM_MS = 1500;
const unsigned long RFID_COOLDOWN_MS = 2500;
const unsigned long SENSOR_INTERVAL_MS = 100;

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
Servo gateServo;

// EXAMPLE UIDs ONLY. Replace after scanning your own cards.
// This example expects 4-byte UIDs.
const byte AMBULANCE_UID[] = {0xDE, 0xAD, 0xBE, 0xEF};
const byte POLICE_UID[]    = {0x11, 0x22, 0x33, 0x44};
const byte FIRE_UID[]      = {0xAA, 0xBB, 0xCC, 0xDD};
const byte AUTH_UID_LENGTH = 4;

bool gateIsOpen = false;
bool vehiclePassed = false;
bool vehicleWasNear = false;
unsigned long clearSince = 0;
unsigned long lastRfidTime = 0;
unsigned long lastSensorTime = 0;

bool uidMatches(const byte *knownUid) {
  if (rfid.uid.size != AUTH_UID_LENGTH) return false;
  for (byte i = 0; i < AUTH_UID_LENGTH; i++) {
    if (rfid.uid.uidByte[i] != knownUid[i]) return false;
  }
  return true;
}

void closeGate() {
  gateServo.write(GATE_CLOSED_ANGLE);
  gateIsOpen = false;
  vehiclePassed = false;
  vehicleWasNear = false;
  clearSince = 0;
  Serial.println(F("Gate closed."));
}

void openGate(const char *vehicleType) {
  if (gateIsOpen) return;
  gateServo.write(GATE_OPEN_ANGLE);
  gateIsOpen = true;
  vehiclePassed = false;
  vehicleWasNear = false;
  clearSince = 0;
  Serial.print(F("AUTHORISED: "));
  Serial.print(vehicleType);
  Serial.println(F(" - gate opened."));
}

void checkRFID() {
  if (millis() - lastRfidTime < RFID_COOLDOWN_MS) return;
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  lastRfidTime = millis();
  if (uidMatches(AMBULANCE_UID)) {
    openGate("AMBULANCE");
  } else if (uidMatches(POLICE_UID)) {
    openGate("POLICE");
  } else if (uidMatches(FIRE_UID)) {
    openGate("FIRE BRIGADE");
  } else {
    Serial.println(F("ACCESS DENIED: unregistered card. Gate remains closed."));
  }
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1;
  return (long)(duration * 0.0343 / 2.0);
}

void checkVehiclePassage() {
  if (!gateIsOpen || millis() - lastSensorTime < SENSOR_INTERVAL_MS) return;
  lastSensorTime = millis();
  long distance = readDistanceCm();

  // Sensor is positioned beyond the barrier in the vehicle path.
  if (distance > 0 && distance <= VEHICLE_DISTANCE_CM) {
    if (!vehicleWasNear) Serial.println(F("Vehicle detected in passage."));
    vehicleWasNear = true;
    vehiclePassed = true;
    clearSince = 0;
    return;
  }

  // Missing echo (-1) is NOT treated as a clear passage.
  if (vehiclePassed && distance > VEHICLE_DISTANCE_CM) {
    if (clearSince == 0) clearSince = millis();
    if (millis() - clearSince >= CLEAR_CONFIRM_MS) {
      Serial.println(F("Vehicle passage complete."));
      closeGate();
    }
  } else if (vehiclePassed && distance == -1) {
    clearSince = 0;
  }
}

void setup() {
  Serial.begin(9600);
  lastRfidTime = millis() - RFID_COOLDOWN_MS; // Allow RFID scans immediately after startup.
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  gateServo.attach(SERVO_PIN);
  gateServo.write(GATE_CLOSED_ANGLE);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println(F("Smart Toll Gate - Emergency Priority ready."));
  Serial.println(F("Only registered emergency RFID cards open the gate."));
}

void loop() {
  checkRFID();
  checkVehiclePassage();
}
