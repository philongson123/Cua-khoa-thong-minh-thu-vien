# Hướng dẫn test module ngày 13/12 (ESP32 30 pin)

> Trạng thái: 💡 **Đề xuất, chưa chốt.** Bảng chân dưới đây được chọn để tránh các chân dễ gây lỗi khi khởi động.
> ⚠️ **Chưa kiểm chứng trên phần cứng thật.** Code mới chỉ biên dịch thử trên máy (xem mục 6).

---

## 1. Bảng đấu nối (ESP32 DevKit 30 pin)

### RC522 (cấp **3.3V**, tuyệt đối không cấp 5V)

| Chân RC522 | Nối vào ESP32 |
|---|---|
| SDA (SS) | **D5** |
| SCK | **D18** |
| MOSI | **D23** |
| MISO | **D19** |
| IRQ | Để trống |
| GND | GND |
| RST | **D4** |
| 3.3V | **3V3** |

### OLED I2C 0.96" (4 chân)

| Chân OLED | Nối vào ESP32 |
|---|---|
| GND | GND |
| VCC | **3V3** |
| SCL | **D22** |
| SDA | **D21** |

### Keypad 3x4 (7 chân, dùng dây Dupont đực–đực)

| Chân keypad (trái → phải, mặt phím hướng lên) | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| Vai trò (giả định) | Hàng 1 | Hàng 2 | Hàng 3 | Hàng 4 | Cột 1 | Cột 2 | Cột 3 |
| Nối vào ESP32 | **D32** | **D33** | **D25** | **D26** | **D27** | **D14** | **D13** |

⚠️ Thứ tự chân keypad mỗi hãng mỗi khác, chưa kiểm chứng với loại đang dùng. Nếu bấm phím mà Serial in ra sai ký tự, đọc mục 4 để sửa trong code (không phải đổi dây).

### Module relay 2 kênh (trong kit), buzzer, LED

| Linh kiện | Chân linh kiện | Nối vào ESP32 |
|---|---|---|
| Relay | VCC | **VIN** (5V từ cổng USB) |
| Relay | GND | GND |
| Relay | IN1 | **D16** (RX2) |
| Relay | IN2 | Để trống (dự phòng) |
| Relay | Tiếp điểm COM + NO | Nối tiếp với LED/đèn tượng trưng cho khóa (xem dưới) |
| Buzzer | + (hoặc I/O) | **D17** (TX2) |
| Buzzer | − | GND |
| LED xanh | Chân dài (+) → điện trở 220Ω | **D2** |
| LED đỏ | Chân dài (+) → điện trở 220Ω | **D15** |
| 2 LED | Chân ngắn (−) | GND |

**Mạch "khóa cửa" giả lập qua relay:** 3V3 → COM của relay; NO → điện trở 220Ω → LED (vàng) → GND. Relay đóng thì LED vàng sáng = cửa mở.

### Vì sao chọn các chân này
- **Không dùng D34, D35, VP (36), VN (39)** cho keypad: các chân này chỉ là chân vào và **không có điện trở kéo lên bên trong**, nên thư viện Keypad đọc sai.
- **Không dùng D12:** nếu bị kéo lên mức cao lúc khởi động, ESP32 sẽ không chạy được.
- **D2 và D15** là chân "strapping", nhưng nối LED xuống GND thì an toàn (chỉ kéo xuống mức thấp).
- **TX0/RX0 (GPIO1/3)** để trống vì dùng cho cổng USB nạp code và Serial Monitor.

---

## 2. Cài đặt (Arduino IDE)

1. **Board:** Tools → Board → esp32 → **ESP32 Dev Module** (máy đang dùng đã cài gói esp32).
2. **Thư viện** (Sketch → Include Library → Manage Libraries):

| Thư viện | Tác giả | Máy đang dùng |
|---|---|---|
| MFRC522 | GithubCommunity | ✅ Đã có (1.4.10) |
| Keypad | Mark Stanley, Alexander Brevig | ✅ Đã có (3.1.1) |
| Adafruit GFX Library | Adafruit | ✅ Đã có |
| Adafruit SH110X | Adafruit | ✅ Đã có (dùng nếu OLED là chip SH1106, loại 1.3") |
| Adafruit SSD1306 | Adafruit | ✅ Đã cài 12/12/2026 (OLED 0.96" thường là SSD1306) |

3. Serial Monitor đặt tốc độ **115200**.
4. Nếu nạp code báo lỗi "Failed to connect": giữ nút **BOOT** trên board khi IDE hiện "Connecting...".

---

## 3. Thứ tự test

Mỗi sketch là một thư mục riêng, mở file `.ino` bên trong bằng Arduino IDE.

| # | Sketch | Cần nối | Đạt khi |
|---|---|---|---|
| 1 | `test01_oled` | OLED | Serial in "Tim thay thiet bi tai 0x3C" (hoặc 0x3D); OLED hiện chữ và số đếm tăng dần |
| 2 | `test02_rc522` | RC522 | Serial in "Phien ban chip: 0x92" (hoặc 0x91, 0x88, 0xB2…); quẹt thẻ in ra UID |
| 3 | `test03_keypad` | Keypad | Bấm phím nào in đúng phím đó; nhập `1234#` báo "MAT KHAU DUNG" |
| 4 | `test04_relay_buzzer_led` | Relay, buzzer, 2 LED | Gõ lệnh 1–5 trong Serial Monitor, thiết bị phản hồi đúng |
| 5 | `test05_tong_hop` | **Tất cả** | Quẹt thẻ: OLED hiện UID; thẻ trong danh sách → relay mở 3 s + LED xanh + bíp ngắn; thẻ lạ → LED đỏ + bíp dài |

Ghi lại kết quả vào bảng ở mục 5. Chụp ảnh mạch và màn hình mỗi bước để đưa vào báo cáo.

---

## 4. Xử lý lỗi thường gặp

| Hiện tượng | Nguyên nhân có thể | Cách xử lý |
|---|---|---|
| test01 báo không tìm thấy thiết bị I2C | Lỏng dây, đảo SDA/SCL | Kiểm tra dây; đổi chỗ SDA/SCL thử |
| Tìm thấy 0x3C nhưng OLED không hiện / hiện nhiễu sọc | OLED là chip SH1106 | Trong code đổi `#define OLED_SH1106 0` thành `1` |
| OLED hiện dấu tiếng Việt thành ký tự lạ | Font mặc định không có dấu | Hiển thị không dấu (code đã viết không dấu) |
| test02 báo phiên bản 0x00 hoặc 0xFF | Sai dây SPI, RC522 chưa hàn chân, thiếu nguồn | Kiểm tra lại 6 dây; chân hàn chắc chưa; đo 3V3 |
| Quẹt thẻ không phản ứng | Thẻ 125 kHz, đưa thẻ quá xa | Dùng thẻ 13,56 MHz đi kèm RC522; áp sát 1–3 cm |
| Keypad in sai ký tự | Thứ tự chân keypad khác giả định | Bấm từng phím, ghi lại; đổi thứ tự số trong `rowPins`/`colPins` |
| Keypad một hàng/cột không ăn | Dây lỏng | Cắm lại dây chân đó |
| Relay chạy ngược (bật thành tắt) | Relay kích mức cao chứ không phải mức thấp | Đổi `RELAY_ACTIVE_LOW true` thành `false` |
| Relay không kêu "tách" | Tín hiệu 3.3V không đủ kích, thiếu nguồn 5V | Kiểm tra VCC relay nối VIN; xem jumper JD-VCC trên module còn cắm chưa |
| Buzzer kêu rè/rất nhỏ | Là buzzer thụ động | Đổi `BUZZER_PASSIVE false` thành `true` |
| ESP32 tự khởi động lại khi relay đóng | Sụt nguồn | Cắm cổng USB khác / cáp tốt hơn |

---

## 5. Bảng ghi kết quả test (điền ngày 13/12)

| Sketch | Kết quả (Đạt/Lỗi) | Ghi chú (địa chỉ I2C, phiên bản chip, thứ tự chân keypad, mức kích relay…) |
|---|---|---|
| test01_oled | | |
| test02_rc522 | | |
| test03_keypad | | |
| test04_relay_buzzer_led | | |
| test05_tong_hop | | |

---

## 6. Trạng thái biên dịch (12/12/2026, gói esp32 3.3.12, board ESP32 Dev Module)

| Sketch | Kết quả |
|---|---|
| test01_oled | ✅ Cả bản SSD1306 (mặc định) và SH1106 |
| test02_rc522 | ✅ Biên dịch được (sau khi sửa lỗi thư viện, xem dưới) |
| test03_keypad | ✅ |
| test04_relay_buzzer_led | ✅ |
| test05_tong_hop | ✅ Cả bản SSD1306 (mặc định) và SH1106 |

**Lỗi thư viện MFRC522 1.4.10 đã sửa trên máy đang dùng:** với gói esp32 3.x, file `~/Documents/Arduino/libraries/MFRC522/src/MFRC522Extended.cpp` báo lỗi *ordered comparison of pointer with integer zero* ở dòng 824 và 847. Đã sửa `backLen > 0` thành `backLen != nullptr` ở 2 dòng đó. Nếu dùng máy khác (máy trường) mà gặp lỗi này, sửa y như vậy.

Biên dịch được **không có nghĩa là chạy đúng trên phần cứng**; phải nạp và test thật ngày 13/12.

---

## 7. Sketch chẩn đoán RC522 (thêm 14/12/2026)

| Sketch | Dùng khi | Cách đọc |
|---|---|---|
| `diag_rc522_spi` | test02 báo phiên bản 0x00/0xFF | Thử đọc RC522 với nhiều kiểu đảo dây và tốc độ chậm; dòng `<== DOC DUOC` cho biết kiểu nối đang dùng |
| `diag_spi_loopback` | Muốn biết lỗi ở ESP32 hay RC522 | Rút dây MOSI/MISO khỏi RC522, nối thẳng D23–D19; 5/5 đúng = chân SPI ESP32 tốt |

**Kết quả 14/12/2026:** RC522 có đèn nguồn, SDA/RST có tín hiệu, nhưng không trả lời ở mọi kiểu nối; loopback D23–D19 đạt 5/5 → **chân SPI phía ESP32 tốt, nghi lỗi ở RC522** (mối hàn chân, dây SCK/GND, hoặc module hỏng).
