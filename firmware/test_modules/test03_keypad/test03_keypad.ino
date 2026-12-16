// test03_keypad: kiem tra keypad 3x4 va thu nhap mat khau
// Day noi: xem HUONG_DAN_TEST.md (ESP32 30 pin)
// Board: Tools -> Board -> "ESP32 Dev Module"
// Neu bam phim in sai ky tu: doi thu tu so trong rowPins / colPins (khong can doi day)

#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};
byte rowPins[ROWS] = {32, 33, 25, 26};  // Hang 1..4
byte colPins[COLS] = {27, 14, 13};      // Cot 1..3

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const char *MAT_KHAU = "1234";  // mat khau thu
String nhap = "";

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== TEST KEYPAD ===");
  Serial.println("Bam tung phim de kiem tra. Nhap 4 so roi bam # de thu mat khau (mac dinh 1234), * de xoa.");
}

void loop() {
  char k = keypad.getKey();
  if (!k) return;

  Serial.printf("Phim: %c\n", k);

  if (k == '*') {
    nhap = "";
    Serial.println("-> Da xoa");
  } else if (k == '#') {
    if (nhap == MAT_KHAU) Serial.println("-> MAT KHAU DUNG");
    else Serial.printf("-> MAT KHAU SAI (da nhap: %s)\n", nhap.c_str());
    nhap = "";
  } else if (nhap.length() < 4) {
    nhap += k;
    Serial.printf("-> Dang nhap: %s\n", nhap.c_str());
  }
}
