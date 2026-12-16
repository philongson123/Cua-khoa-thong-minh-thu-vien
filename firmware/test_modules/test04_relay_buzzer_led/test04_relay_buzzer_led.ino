// test04_relay_buzzer_led: dieu khien relay, buzzer, LED bang lenh tu Serial Monitor
// Day noi: xem HUONG_DAN_TEST.md (ESP32 30 pin)
// Board: Tools -> Board -> "ESP32 Dev Module"
// Serial Monitor: 115200, chon "No line ending" hoac "Newline" deu duoc

const int PIN_RELAY    = 16;
const int PIN_BUZZER   = 17;
const int PIN_LED_XANH = 2;
const int PIN_LED_DO   = 15;

// Module relay pho bien kich muc THAP (LOW = dong relay). Neu chay nguoc, doi thanh false.
#define RELAY_ACTIVE_LOW true
// Buzzer chu dong (active) chi can cap dien la keu. Neu keu re/rat nho, doi thanh true.
#define BUZZER_PASSIVE false

bool relayDangBat = false;

void relaySet(bool on) {
  relayDangBat = on;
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

void inMenu() {
  Serial.println("\nLenh:");
  Serial.println("  1 = Mo khoa 3 giay (relay dong roi nha)");
  Serial.println("  2 = Bat/tat relay (giu)");
  Serial.println("  3 = Bip ngan");
  Serial.println("  4 = Nhay LED xanh");
  Serial.println("  5 = Nhay LED do");
}

void setup() {
  // Dat muc "tat" truoc khi bat OUTPUT de relay khong dong luc khoi dong
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? HIGH : LOW);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_XANH, OUTPUT);
  pinMode(PIN_LED_DO, OUTPUT);
  relaySet(false);
  digitalWrite(PIN_BUZZER, LOW);

  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== TEST RELAY / BUZZER / LED ===");
  inMenu();
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case '1':
      Serial.println("-> Mo khoa 3 giay");
      relaySet(true);
      delay(3000);
      relaySet(false);
      Serial.println("-> Da khoa lai");
      break;
    case '2':
      relaySet(!relayDangBat);
      Serial.printf("-> Relay dang %s\n", relayDangBat ? "BAT (cua mo)" : "TAT (cua khoa)");
      break;
    case '3':
      Serial.println("-> Bip");
      bip(150);
      break;
    case '4':
      Serial.println("-> LED xanh");
      digitalWrite(PIN_LED_XANH, HIGH); delay(1000); digitalWrite(PIN_LED_XANH, LOW);
      break;
    case '5':
      Serial.println("-> LED do");
      digitalWrite(PIN_LED_DO, HIGH); delay(1000); digitalWrite(PIN_LED_DO, LOW);
      break;
    case '\n': case '\r': case ' ':
      break;
    default:
      inMenu();
  }
}
