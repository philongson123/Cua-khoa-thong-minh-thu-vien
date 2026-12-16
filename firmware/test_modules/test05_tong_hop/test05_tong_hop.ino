// test05_tong_hop: chay tat ca module cung luc de kiem tra khong xung dot
// Quet the: OLED hien UID; the co trong DANH_SACH -> mo relay 3 s + LED xanh + bip ngan
//           the la -> LED do + bip dai
// Bam keypad: OLED hien phim vua bam
// Day noi: xem HUONG_DAN_TEST.md (ESP32 30 pin)
// Board: Tools -> Board -> "ESP32 Dev Module"

#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>

// ---------- OLED ----------
#define OLED_SH1106 0
#if OLED_SH1106
#include <Adafruit_SH110X.h>
Adafruit_SH1106G display(128, 64, &Wire, -1);
#define OLED_WHITE SH110X_WHITE
#define OLED_BEGIN(addr) display.begin(addr, true)
#else
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire, -1);
#define OLED_WHITE SSD1306_WHITE
#define OLED_BEGIN(addr) display.begin(SSD1306_SWITCHCAPVCC, addr)
#endif
const uint8_t OLED_ADDR = 0x3C;  // doi theo ket qua test01 neu can

// ---------- Bang chan (ESP32 30 pin) ----------
const int PIN_SDA = 21, PIN_SCL = 22;
const int PIN_SCK = 18, PIN_MISO = 19, PIN_MOSI = 23, PIN_SS = 5, PIN_RST = 4;
const int PIN_RELAY = 16, PIN_BUZZER = 17, PIN_LED_XANH = 2, PIN_LED_DO = 15;
byte rowPins[4] = {32, 33, 25, 26};
byte colPins[3] = {27, 14, 13};

#define RELAY_ACTIVE_LOW true
#define BUZZER_PASSIVE false
const uint32_t THOI_GIAN_MO_MS = 3000;

// ---------- Danh sach the thu (sua theo UID in ra o test02) ----------
const char *DANH_SACH[] = {
  "4A:3F:B2:1C",
};
const int SO_THE = sizeof(DANH_SACH) / sizeof(DANH_SACH[0]);

// ---------- Doi tuong ----------
MFRC522 rfid(PIN_SS, PIN_RST);
char keys[4][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'},{'*','0','#'}};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 3);

bool oledOk = false;
uint32_t moLucMs = 0;
bool dangMo = false;

void relaySet(bool on) {
  digitalWrite(PIN_RELAY, (on != RELAY_ACTIVE_LOW) ? HIGH : LOW);
}

void bip(int ms) {
#if BUZZER_PASSIVE
  tone(PIN_BUZZER, 2000, ms);
  delay(ms);
#else
  digitalWrite(PIN_BUZZER, HIGH);
  delay(ms);
  digitalWrite(PIN_BUZZER, LOW);
#endif
}

void hienThi(const String &dong1, const String &dong2) {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextColor(OLED_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("KIEM SOAT THU VIEN");
  display.drawLine(0, 10, 127, 10, OLED_WHITE);
  display.setCursor(0, 16);
  display.setTextSize(2);
  display.println(dong1);
  display.setTextSize(1);
  display.setCursor(0, 44);
  display.println(dong2);
  display.display();
}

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

bool theHopLe(const String &uid) {
  for (int i = 0; i < SO_THE; i++) {
    if (uid.equalsIgnoreCase(DANH_SACH[i])) return true;
  }
  return false;
}

void setup() {
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? HIGH : LOW);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_XANH, OUTPUT);
  pinMode(PIN_LED_DO, OUTPUT);
  relaySet(false);

  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== TEST TONG HOP ===");

  Wire.begin(PIN_SDA, PIN_SCL);
  oledOk = OLED_BEGIN(OLED_ADDR);
  Serial.println(oledOk ? "OLED OK" : "LOI: OLED");

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_SS);
  rfid.PCD_Init();
  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.printf("RC522 phien ban: 0x%02X %s\n", v, (v == 0x00 || v == 0xFF) ? "(LOI)" : "(OK)");

  hienThi("SAN SANG", "Quet the / bam phim");
}

void loop() {
  // Tu khoa lai sau THOI_GIAN_MO_MS (khong dung delay de van doc the/phim)
  if (dangMo && millis() - moLucMs >= THOI_GIAN_MO_MS) {
    dangMo = false;
    relaySet(false);
    digitalWrite(PIN_LED_XANH, LOW);
    hienThi("SAN SANG", "Quet the / bam phim");
  }

  char k = keypad.getKey();
  if (k) {
    Serial.printf("Phim: %c\n", k);
    hienThi(String("PHIM: ") + k, "Keypad OK");
  }

  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String uid = uidToString(rfid.uid);
    Serial.printf("UID: %s\n", uid.c_str());
    if (theHopLe(uid)) {
      Serial.println("-> Hop le, mo khoa");
      relaySet(true);
      digitalWrite(PIN_LED_XANH, HIGH);
      dangMo = true;
      moLucMs = millis();
      hienThi("MOI VAO", uid);
      bip(100);
    } else {
      Serial.println("-> The la, tu choi");
      hienThi("TU CHOI", uid);
      digitalWrite(PIN_LED_DO, HIGH);
      bip(600);
      digitalWrite(PIN_LED_DO, LOW);
    }
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }
}
