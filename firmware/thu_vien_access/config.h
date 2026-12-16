// config.h - cau hinh chung cua firmware
// Chi can sua file nay (va secrets.h) khi doi phan cung.
#pragma once

// Board: ESP32 30 pin -> Tools > Board: "ESP32 Dev Module"

// ================== BANG CHAN ==================
#define PIN_SDA       21
#define PIN_SCL       22
#define PIN_RC_SCK    18
#define PIN_RC_MISO   19
#define PIN_RC_MOSI   23
#define PIN_RC_SS      5
#define PIN_RC_RST     4
#define PIN_RELAY     16
#define PIN_BUZZER    17
#define PIN_LED_XANH   2
#define PIN_LED_DO    15
static const uint8_t KEYPAD_ROWS_PINS[4] = {32, 33, 25, 26};
static const uint8_t KEYPAD_COLS_PINS[3] = {27, 14, 13};

// ================== PHAN CUNG (sua theo ket qua test01-04) ==================
#define OLED_SH1106       0      // 0 = SSD1306, 1 = SH1106
#define OLED_ADDR         0x3C   // dia chi I2C in ra o test01
#define RELAY_ACTIVE_LOW  true   // test04: relay chay nguoc thi doi thanh false
#define BUZZER_PASSIVE    false  // test04: buzzer keu re thi doi thanh true

// ================== THOI GIAN ==================
#define THOI_GIAN_MO_CUA_MS      3000    // relay mo bao lau moi lan
#define THOI_GIAN_NAP_THE_MS     10000   // cua so nap the sau khi nhap dung ma (da chot 10 s)
#define CHONG_QUET_DUP_MS        5000    // bo qua cung 1 the quet lai trong khoang nay
#define CHONG_DUP_SAU_NAP_MS     2000    // nhu tren, nhung ngay sau khi quet trong cua so nap the (de quet vao duoc ngay)
#define HET_HAN_NHAP_MA_MS       10000   // dang nhap ma ma bo do qua lau thi huy
#define HET_HAN_DOI_MA_MS        20000   // che do doi ma: 20 s khong bam phim thi huy
#define SO_LAN_SAI_TOI_DA        5       // F13: sai mat khau lien tiep bao nhieu lan thi khoa keypad
#define THOI_GIAN_KHOA_PHIM_MS   60000   // F13: khoa keypad bao lau (quet the van dung duoc)
#define THOI_GIAN_THONG_BAO_MS   2000    // thong bao tren OLED hien bao lau
#define CHU_KY_GUI_TRANG_THAI_MS 30000   // gui trang thai dinh ky len CoreIoT

// ================== KHAC ==================
#define MAT_KHAU_MAC_DINH  "1234"   // dung khi chua tung doi mat khau (doi tu dashboard)
#define MA_VAO_DOI_MA      "0000"   // khi cong tac "cho phep doi ma" bat: bam ma nay de vao che do doi ma
#define SO_THE_TOI_DA      100
#define MUI_GIO            "ICT-7"  // gio Viet Nam, dung de reset so lieu cuoi ngay
