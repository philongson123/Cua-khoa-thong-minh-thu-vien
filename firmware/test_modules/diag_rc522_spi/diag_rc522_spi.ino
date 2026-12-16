// diag_rc522_spi: chan doan khi test02 bao "Phien ban chip: 0x00 / 0xFF"
// Thu doc thanh ghi VersionReg cua RC522 voi nhieu kieu noi day hay bi nham
// (dao MOSI/MISO, dao SDA/RST) va toc do SPI cham. Khong can doi day.
// Board: ESP32 Dev Module. Serial Monitor 115200.

#include <SPI.h>

struct Cau {
  const char *ten;
  int sck, miso, mosi, ss, rst;
};

// Bang chan chuan: SCK 18, MISO 19, MOSI 23, SS 5, RST 4
Cau cacCau[] = {
  {"Chuan (dung bang noi)",      18, 19, 23, 5, 4},
  {"Dao MOSI <-> MISO",          18, 23, 19, 5, 4},
  {"Dao SDA(SS) <-> RST",        18, 19, 23, 4, 5},
  {"Dao ca hai",                 18, 23, 19, 4, 5},
  {"Dao SCK <-> MOSI",           23, 19, 18, 5, 4},
  {"Dao SCK <-> MISO",           19, 18, 23, 5, 4},
};

byte docVersion(const Cau &c, uint32_t hz) {
  SPI.end();
  pinMode(c.rst, OUTPUT);
  digitalWrite(c.rst, LOW);  delay(5);
  digitalWrite(c.rst, HIGH); delay(60);   // RC522 can ~50 ms sau reset
  pinMode(c.ss, OUTPUT);
  digitalWrite(c.ss, HIGH);
  SPI.begin(c.sck, c.miso, c.mosi, c.ss);
  SPI.beginTransaction(SPISettings(hz, MSBFIRST, SPI_MODE0));
  digitalWrite(c.ss, LOW);
  SPI.transfer(0x80 | (0x37 << 1));  // doc thanh ghi VersionReg (0x37)
  byte v = SPI.transfer(0x00);
  digitalWrite(c.ss, HIGH);
  SPI.endTransaction();
  return v;
}

void docMucChan() {
  // RC522 MISO o trang thai tha noi khi SS cao; chi doc de tham khao
  int pins[] = {18, 19, 23, 5, 4};
  Serial.print("Muc logic cac chan (INPUT_PULLDOWN): ");
  for (int p : pins) {
    pinMode(p, INPUT_PULLDOWN);
    delay(2);
    Serial.printf("GPIO%d=%d  ", p, digitalRead(p));
  }
  Serial.println();
}

void chayChanDoan() {
  Serial.println("\n=== CHAN DOAN RC522 ===");
  bool timThay = false;
  for (auto &c : cacCau) {
    byte v1 = docVersion(c, 4000000);
    byte v2 = docVersion(c, 200000);
    bool ok = (v1 != 0x00 && v1 != 0xFF) || (v2 != 0x00 && v2 != 0xFF);
    Serial.printf("%-24s 4MHz: 0x%02X | 200kHz: 0x%02X %s\n", c.ten, v1, v2, ok ? "<== DOC DUOC" : "");
    if (ok) timThay = true;
  }
  docMucChan();
  if (!timThay) {
    Serial.println("KET QUA: khong cau hinh nao doc duoc. Nghi ngo: dien 3.3V/GND, chan han RC522, day dut, hoac RC522 hong.");
  } else {
    Serial.println("KET QUA: co cau hinh doc duoc -> day dang noi theo cau hinh do (xem dong co '<== DOC DUOC').");
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);
  chayChanDoan();
}

void loop() {
  delay(5000);
  chayChanDoan();
}
