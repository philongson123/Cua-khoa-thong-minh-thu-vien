#include <Adafruit_SH110X.h>
#include <splash.h>

// test01_oled: quet bus I2C va hien thi thu len OLED
// Day noi: xem HUONG_DAN_TEST.md (ESP32 30 pin)
// Board: Tools -> Board -> "ESP32 Dev Module"

#include <Wire.h>
#include <Adafruit_GFX.h>

// 0 = OLED chip SSD1306 (thuong gap o loai 0.96")
// 1 = OLED chip SH1106 (thuong gap o loai 1.3")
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

const int PIN_SDA = 21;
const int PIN_SCL = 22;

bool oledOk = false;
uint32_t counter = 0;

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(PIN_SDA, PIN_SCL);

  Serial.println("\n=== TEST OLED ===");
  Serial.println("Quet bus I2C...");
  uint8_t found = 0, addr = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("Tim thay thiet bi tai 0x%02X\n", a);
      if (!found) addr = a;
      found++;
    }
  }
  if (!found) {
    Serial.println("LOI: khong tim thay thiet bi I2C. Kiem tra day SDA/SCL, VCC, GND.");
    return;
  }

  if (!OLED_BEGIN(addr)) {
    Serial.println("LOI: khoi tao OLED that bai. Thu doi OLED_SH1106 trong code.");
    return;
  }
  oledOk = true;
  Serial.println("OLED OK. Neu man hinh nhieu/soc, doi OLED_SH1106 = 1.");

  display.clearDisplay();
  display.setTextColor(OLED_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("OLED OK");
  display.printf("Dia chi I2C: 0x%02X\n", addr);
  display.setTextSize(2);
  display.setCursor(0, 24);
  display.println("THU VIEN");
  display.display();
}

void loop() {
  if (!oledOk) return;
  display.fillRect(0, 48, 128, 16, 0);  // xoa dong cuoi
  display.setTextSize(1);
  display.setCursor(0, 52);
  display.printf("Dem: %lu", (unsigned long)counter++);
  display.display();
  delay(1000);
}
