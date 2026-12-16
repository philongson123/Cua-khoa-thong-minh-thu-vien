// diag_spi_loopback: kiem tra chan SPI cua ESP32 KHONG can RC522
// Cach lam: rut 2 dau day MOSI va MISO khoi RC522,
//           noi thang D23 (MOSI) voi D19 (MISO) bang 1 day.
// Dat: gui byte nao nhan lai dung byte do.
// Board: ESP32 Dev Module. Serial Monitor 115200.

#include <SPI.h>

const int PIN_SCK = 18, PIN_MISO = 19, PIN_MOSI = 23, PIN_SS = 5;

void setup() {
  Serial.begin(115200);
  delay(800);
  pinMode(PIN_MISO, INPUT_PULLDOWN);
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_SS);
}

void loop() {
  const byte mau[] = {0xA5, 0x3C, 0xFF, 0x00, 0x81};
  int dung = 0;
  Serial.print("\n=== LOOPBACK D23 -> D19 === ");
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  for (byte g : mau) {
    byte n = SPI.transfer(g);
    Serial.printf("gui 0x%02X nhan 0x%02X | ", g, n);
    if (n == g) dung++;
  }
  SPI.endTransaction();
  Serial.printf("\nKET QUA: %d/5 dung -> %s\n", dung,
                dung == 5 ? "CHAN SPI ESP32 + DAY TOT" : "CHUA NOI D23-D19, HOAC DAY/CHAN ESP32 LOI");
  delay(2000);
}
