# Hệ thống kiểm soát bạn đọc ra, vào thư viện

Đồ án chuyên ngành **HK261-DAGD1-552**. Hệ thống dùng ESP32 để mở cửa thư viện bằng thẻ RFID hoặc mật khẩu, đếm số người đang ở trong, và theo dõi, điều khiển từ xa qua CoreIoT.

> **Trạng thái (16/12/2026):** đang làm giai đoạn 1, đã kiểm thử trên mạch; còn chờ xác nhận phần tự đưa số người về 0 khi sang ngày mới.

## Tính năng

| Tính năng | Tình trạng |
|---|---|
| Quẹt thẻ đã đăng ký để mở cửa | Đã chạy trên mạch |
| Phân biệt vào/ra bằng một đầu đọc, đếm số người đang ở trong | Đã chạy trên mạch |
| Nhập mật khẩu trên keypad để mở cửa và nạp thẻ mới trong 10 giây | Đã chạy trên mạch |
| Gửi số liệu và lịch sử ra/vào lên dashboard CoreIoT | Đã chạy trên mạch |
| Đổi mật khẩu bằng keypad khi dashboard cho phép | Đã chạy trên mạch |
| Mở cửa, giữ cửa mở từ dashboard | Đã chạy trên mạch |
| Đưa số người về 0 từ dashboard | Đã chạy trên mạch |
| Tự đưa số người về 0 khi sang ngày mới | Đã viết, chờ xác nhận |
| Khóa, mở lại, xóa thẻ từ dashboard | Đã chạy trên mạch |
| Khóa keypad 60 giây khi sai mật khẩu 5 lần liên tiếp | Đã chạy trên mạch |
| Hiện tên, MSSV từ thẻ sinh viên; cơ sở dữ liệu riêng | Để giai đoạn 2 |

Khi mất WiFi, máy vẫn quẹt thẻ, nhập mật khẩu và đếm người. Các sự kiện xảy ra lúc mất mạng chưa được gửi bù lên CoreIoT.

## Sơ đồ hệ thống

```
Thẻ RFID ──► RC522 ──┐
Keypad 3x4 ──────────┼──► ESP32 ──WiFi/MQTT──► CoreIoT (dashboard)
                     │      ▲                       │
OLED, còi, LED ◄─────┤      └── lệnh điều khiển ◄───┘
Relay (khóa cửa) ◄───┘
```

Giai đoạn 1 dùng relay với đèn LED để tượng trưng cho khóa cửa.

## Phần cứng và nối chân

Board: **ESP32 30 pin** (ESP32-WROOM-32).

| Thiết bị | Chân thiết bị → GPIO của ESP32 |
|---|---|
| RC522 (**chỉ cấp 3.3V**) | SDA/SS → 5, SCK → 18, MOSI → 23, MISO → 19, RST → 4 |
| OLED 0.96" I2C (SSD1306, địa chỉ 0x3C) | SDA → 21, SCL → 22 |
| Keypad 3x4 | Hàng → 32, 33, 25, 26; cột → 27, 14, 13 |
| Relay 5V (kích mức thấp) | IN1 → 16 |
| Còi (buzzer chủ động) | 17 |
| LED xanh / LED đỏ (qua điện trở 220Ω) | 2 / 15 |

RC522 chỉ đọc thẻ **13,56 MHz** (MIFARE Classic 1K, NTAG213/215), không đọc được thẻ 125 kHz. Cách nối chi tiết: [HUONG_DAN_TEST.md](firmware/test_modules/HUONG_DAN_TEST.md).

## Cài đặt và nạp code

1. Cài **Arduino IDE** và gói board **esp32** của Espressif (đã biên dịch với bản 3.3.12).
2. Cài các thư viện: **MFRC522**, **Keypad**, **Adafruit GFX Library**, **Adafruit SSD1306**.
3. Trong `firmware/thu_vien_access/`, chép `secrets.example.h` thành `secrets.h`, rồi điền tên WiFi (2.4 GHz), mật khẩu WiFi và access token của device trên CoreIoT. Nếu giữ nguyên giá trị mẫu thì máy chạy offline.
4. Mở `firmware/thu_vien_access/thu_vien_access.ino`, chọn board **ESP32 Dev Module** và cổng, rồi bấm Upload.
5. Mở Serial Monitor ở tốc độ **115200** để xem log.

**Lỗi có thể gặp:** MFRC522 1.4.10 báo `ordered comparison of pointer with integer zero` khi biên dịch. Cách sửa nằm ở mục 6 của [HUONG_DAN_TEST.md](firmware/test_modules/HUONG_DAN_TEST.md).

> **Bảo mật:** không đưa `secrets.h` lên GitHub (đã chặn trong `.gitignore`). Mật khẩu keypad mặc định là `1234`, nên đổi trước khi dùng.

## Cách dùng nhanh

| Thao tác | Kết quả |
|---|---|
| Quẹt thẻ đã nạp | Cửa mở 3 giây, tính lượt vào hoặc ra |
| Bấm mật khẩu rồi `#` | Cửa mở, có 10 giây để quẹt thẻ mới cần nạp |
| Bật "Cho phép đổi mã" trên dashboard, bấm `0000`, rồi bấm 4 số mới | Lưu mật khẩu mới |

Danh sách đầy đủ, cách dựng dashboard và các lệnh RPC: [HUONG_DAN_FIRMWARE.md](firmware/thu_vien_access/HUONG_DAN_FIRMWARE.md).

## Cấu trúc thư mục

```
├── KE_HOACH_DO_AN.md        Kế hoạch, tiến độ, các quyết định đã chốt
├── KIEM_THU_TONG_THE.md     Bảng kiểm thử tổng thể
└── firmware/
    ├── thu_vien_access/     Firmware chính
    └── test_modules/        Sketch thử riêng từng linh kiện
```

## Hạn chế đã biết

- Không đếm được người đi theo mà không quẹt thẻ. Khách vào bằng mật khẩu cũng không được tính vào số người.
- Quên quẹt thẻ khi ra thì số người bị lệch cho tới lần đưa về 0 tiếp theo.
- Hệ thống chỉ kiểm tra mã UID của thẻ, nên thẻ có thể bị sao chép.
- Kết nối tới CoreIoT dùng MQTT cổng 1883, không mã hóa.
