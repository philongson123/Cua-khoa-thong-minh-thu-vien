// test02_rc522: kiem tra giao tiep RC522 va doc UID the
// Day noi: xem HUONG_DAN_TEST.md (ESP32 30 pin)
// Board: Tools -> Board -> "ESP32 Dev Module"
// CHU Y: RC522 chi cap 3.3V

#include <SPI.h>
#include <MFRC522.h>

const int PIN_SCK  = 18;
const int PIN_MISO = 19;
const int PIN_MOSI = 23;
const int PIN_SS   = 5;
const int PIN_RST  = 4;

MFRC522 rfid(PIN_SS, PIN_RST);

String uidToString(const MFRC522::Uid &uid) {
  String s;
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) s += "0";
    s += String(uid.uidByte[i], HEX);
    if (i < uid.size - 1) s += ":";
  }
  s.toUpperCase();
  return s;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== TEST RC522 ===");

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_SS);
  rfid.PCD_Init();
  delay(50);

  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.printf("Phien ban chip: 0x%02X\n", v);
  if (v == 0x00 || v == 0xFF) {
    Serial.println("LOI: khong giao tiep duoc RC522. Kiem tra day SPI, nguon 3.3V, chan da han chua.");
  } else {
    Serial.println("RC522 OK. Dua the lai gan dau doc (1-3 cm)...");
  }
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  MFRC522::PICC_Type type = rfid.PICC_GetType(rfid.uid.sak);
  Serial.print("UID: ");
  Serial.print(uidToString(rfid.uid));
  Serial.print(" | So byte: ");
  Serial.print(rfid.uid.size);
  Serial.print(" | Loai: ");
  Serial.println(rfid.PICC_GetTypeName(type));

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
