/*
  RFID UID Reader Helper
  Open Serial Monitor at 9600 baud and tap one card at a time.
  Wiring: SS D4, SCK D13, MOSI D11, MISO D12, RST D5,
  3.3V to 3.3V and GND to GND.
  MFRC522 is a 3.3V module. Level-shift Uno outputs SCK, MOSI,
  SS and RST to protect the reader.
*/
#include <SPI.h>
#include <MFRC522.h>
#define RFID_SS_PIN 4
#define RFID_RST_PIN 5
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println(F("Tap an RFID card to read its UID."));
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;
  Serial.print(F("UID length: "));
  Serial.println(rfid.uid.size);
  Serial.print(F("UID bytes: {"));
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(F("0x"));
    if (rfid.uid.uidByte[i] < 0x10) Serial.print('0');
    Serial.print(rfid.uid.uidByte[i], HEX);
    if (i + 1 < rfid.uid.size) Serial.print(F(", "));
  }
  Serial.println(F("}"));
  Serial.println(F("Copy these bytes into the matching UID array."));
  Serial.println();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(1000);
}
