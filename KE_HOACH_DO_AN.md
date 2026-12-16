# Kế hoạch đồ án chuyên ngành

> **Trạng thái tài liệu:** v1.6 (16/12/2026). **Kế hoạch giai đoạn 1 đã chốt.** Vẫn còn vài chi tiết ghi 💡 (đề xuất) sẽ chốt khi làm; hạn giai đoạn cuối chưa xác định.
> Ký hiệu: ✅ **Đã chốt** · 💡 **Đề xuất, chưa chốt** · ❓ **Câu hỏi mở** · ⚠️ **Chưa kiểm chứng**

---

## 1. Thông tin đề tài

| Mục | Nội dung | Trạng thái |
|---|---|---|
| Mã đề tài | HK261-DAGD1-552 | ✅ |
| Tên đề tài | Hệ thống kiểm soát bạn đọc ra, vào thư viện | ✅ |
| Bài toán | An ninh ra vào thư viện; đếm số người đang ở trong thư viện | ✅ |
| Hạn giai đoạn 1 | Trong 1 tuần, tức khoảng **19/12/2026** (quy đổi từ "1 tuần") | ✅ |
| Hạn giai đoạn cuối (hạn 2) | Chưa xác định | ❓ |
| Hình thức | Làm **cá nhân** | ✅ |

---

## 2. Yêu cầu chức năng

### 2.1. Đã chốt ✅ (theo mô tả đề tài)

- **F1 – Quẹt thẻ mở cửa:** Đọc thẻ NFC/RFID; nếu UID thẻ có trong cơ sở dữ liệu thì kích relay mở khóa.
- **F2 – Nhập mật khẩu keypad = mở khóa + nạp thẻ** (cập nhật 12/12/2026): nhập đúng mật khẩu 4 ký tự → **relay mở khóa ngay**, đồng thời mở cửa sổ **10 giây** để nạp thẻ mới.
  - Có quẹt thẻ mới trong 10 s → lưu thẻ vào cơ sở dữ liệu.
  - Không quẹt thẻ → chỉ mở khóa, dùng cho **khách mời không có thẻ** (✅ 14/12/2026: **không thống kê khách**).
- **F3 – Kết nối WiFi tới CoreIoT:** Có dashboard để theo dõi và điều khiển từ xa, gồm:
  - **F3a – Bật/tắt relay mở khóa từ dashboard.**
  - **F3b – Đổi mật khẩu keypad từ dashboard** (mật khẩu mới lưu vào flash ESP32, mất điện không mất).
- **F4 – Lưu lịch sử ra/vào và đếm số người** đang ở trong thư viện.
- **F5 – Phân biệt vào/ra bằng một đầu đọc, đảo trạng thái** (phương án B, mục 4): thẻ đang "ngoài" quẹt → tính VÀO; đang "trong" quẹt → tính RA.

### 2.2. Đề xuất bổ sung 💡 (chưa chốt)

| Mã | Tính năng | Lý do |
|---|---|---|
| F7 | Hiển thị trên OLED: trạng thái, số người hiện tại (đã có) · **tên/MSSV bạn đọc → giai đoạn 2** ✅ 16/12/2026 | Phản hồi cho người dùng |
| F8 | Còi buzzer + LED xanh/đỏ báo hợp lệ / từ chối ✅ làm ở giai đoạn 1 (16/12/2026) | Rẻ, dễ làm, trực quan |
| F9 | Xóa / khóa thẻ từ dashboard ✅ làm ở giai đoạn 1 (16/12/2026) | Quản lý thẻ mất |
| F11 | Chạy offline: mất WiFi vẫn kiểm tra thẻ được, có mạng lại thì đồng bộ log | Thiết bị không bị "chết" khi rớt mạng |
| F12 | Đặt lại số người về 0 (cuối ngày / từ dashboard) ✅ làm ở giai đoạn 1 (16/12/2026) | Sửa sai lệch tích lũy |
| F13 | Khóa keypad tạm thời nếu nhập sai mật khẩu nhiều lần ✅ làm ở giai đoạn 1 (16/12/2026); 💡 5 lần / 60 s | An ninh cho F2 |

---

## 3. Phần cứng

### 3.1. Linh kiện chính ✅

- ✅ **Board: ESP32 30 pin** (xem mục 3.3), dùng kèm module relay rời
- Module đọc thẻ **MFRC522** (RC522)
- Thẻ NFC / RFID → ✅ **chỉ dùng thẻ 13,56 MHz** (MIFARE Classic 1K hoặc NTAG213/215); không dùng thẻ 125 kHz, không hỗ trợ điện thoại
- Màn hình **OLED**
- **Keypad 3x4**

### 3.2. Lưu ý kỹ thuật quan trọng ⚠️ (điểm 1–2 đã chốt cách xử lý)

1. **RC522 chỉ đọc thẻ tần số 13,56 MHz** (MIFARE Classic, MIFARE Ultralight, NTAG…). Thẻ RFID **125 kHz** (loại EM4100 hay dùng cho thẻ chấm công giá rẻ) **RC522 không đọc được**. → ✅ Đã chốt: chỉ dùng thẻ 13,56 MHz, không thêm module 125 kHz.
2. **Điện thoại NFC:** nhiều điện thoại phát UID ngẫu nhiên hoặc không giả lập thẻ ổn định; RC522 đọc điện thoại không đáng tin. ✅ Đã chốt: **không** hỗ trợ điện thoại trong phạm vi đồ án.
3. **Mật khẩu chung:** ai biết mã đều mở cửa và nạp thẻ được. ✅ Chấp nhận vì chỉ quản lý giữ mã; nên ghi vào phần hạn chế của báo cáo và nhắc đổi mã định kỳ từ dashboard (F3b).
4. **Bảo mật UID:** chỉ so UID thì thẻ có thể bị sao chép (thẻ "magic"). Với mức đồ án có thể chấp nhận, nhưng nên nêu trong phần hạn chế của báo cáo.

### 3.3. Board ESP32 ✅ Đã chốt (16/12/2026): chỉ dùng ESP32 30 pin

- Chip ESP32 thường (WROOM-32), có sẵn, đủ chân cho toàn bộ module của đồ án (bảng chân ở mục 3.3d).
- Board không có relay sẵn → dùng module relay rời.
- RC522 phải được hàn chân chắc chắn và **cấp 3.3V, không cấp 5V**.

### 3.3b. Ảnh tham khảo (12/12/2026)
- Ảnh 1: ESP32 30 pin gắn trên đế mở rộng có hàng chân G-V-S và jack nguồn DC.
- Ảnh 2: Keypad 3x4 màng mềm, đầu cắm 7 lỗ.
- Ảnh 3: Bộ ESP32 Basic Starter Kit (ESP32, module 2 relay, OLED, buzzer, LED, breadboard, dây Dupont). ✅ **Đã có** bộ này.

### 3.3c. Linh kiện có sẵn và cần mua

**✅ Đã có:** ESP32 30 pin; bộ ESP32 Basic Starter Kit (module 2 relay, OLED, buzzer, LED, điện trở, breadboard, dây Dupont).

**💡 Cần mua (chưa chốt):**

| Linh kiện | SL | Ghi chú |
|---|---|---|
| Module RC522 | 1 | Ưu tiên loại **đã hàn chân**; thường kèm 1 thẻ + 1 móc khóa |
| Thẻ MIFARE Classic 1K (hoặc NTAG213/215) | 3–5 | Đủ để thử nhiều bạn đọc, thẻ lạ, nạp thẻ mới |
| Keypad 3x4 màng mềm | 1 | Như ảnh 2 |
| Dây Dupont đực–đực | ~10 | Nối keypad (đầu cái) vào board/breadboard |

**Kiểm tra ngay khi test (13/12):**
- OLED trong kit đã hàn chân chưa; là loại I2C (4 chân GND–VCC–SCL–SDA) hay SPI.
- Module relay trong kit kích được bằng tín hiệu 3.3V của ESP32 không; kích mức cao hay mức thấp.

### 3.3d. Bảng đấu nối cho ESP32 30 pin 💡

Xem [firmware/test_modules/HUONG_DAN_TEST.md](firmware/test_modules/HUONG_DAN_TEST.md): bảng chân, cài đặt, 5 sketch test cho ngày 13/12, bảng ghi kết quả.

### 3.4. Ước lượng GPIO cần dùng 💡

| Thiết bị | Giao tiếp | Số chân |
|---|---|---|
| RC522 (1 module) | SPI: SCK, MOSI, MISO, SS, RST | 5 |
| OLED SSD1306 0.96" | I2C: SDA, SCL | 2 |
| Keypad 3x4 | Ma trận | 7 |
| Buzzer + 2 LED | GPIO | 3 |
| Relay (module rời, 1–2 kênh) | GPIO | 1–2 |
| **Tổng** | | **~16–19 chân** (bớt được nếu bỏ LED, hoặc nối RST của RC522 cố định) |

### 3.5. Phần cứng phụ 💡

- Module relay 5V (loại có opto, kích được bằng tín hiệu 3.3V; ⚠️ cần thử thực tế)
- Dây Dupont đủ loại: đực–cái, đực–đực, cái–cái
- ✅ **Giai đoạn 1: relay đóng/ngắt LED hoặc đèn nhỏ tượng trưng cho khóa cửa**, không dùng khóa điện từ thật
- Giai đoạn cuối (💡 chưa chốt): lắp khóa chốt điện từ 12V, kèm nguồn 12V riêng và diode chống dòng ngược
- Hộp/mô hình cổng thư viện để demo

---

## 4. Bài toán phân biệt VÀO / RA ✅ Đã chốt: phương án B

✅ **Dùng một đầu đọc RC522, đảo trạng thái theo thẻ:** mỗi thẻ có trường `vi_tri` (trong/ngoài). Thẻ đang "ngoài" quẹt → tính VÀO, số người +1; đang "trong" quẹt → tính RA, số người −1.

Các phương án đã cân nhắc nhưng không chọn: A (hai đầu đọc), C (một đầu đọc + cảm biến hồng ngoại).

**Cách giảm nhược điểm của B** 💡 (chưa chốt):
- **Chống quẹt đúp:** bỏ qua cùng một thẻ quẹt lại trong vòng ~5 giây (tránh vào rồi bị tính ra ngay).
- **OLED hiển thị rõ "VÀO" hay "RA"** sau mỗi lần quẹt để người dùng biết hệ thống hiểu đúng chưa.
- **Quên quẹt ra:** cuối ngày (giờ đóng cửa) tự đặt mọi thẻ về "ngoài" và số người về 0; dashboard có nút sửa trạng thái từng thẻ.
- **Số người không âm:** chặn giá trị dưới 0, ghi log cảnh báo nếu xảy ra.
- Nêu rõ trong báo cáo hạn chế: không đếm được người đi theo không quẹt thẻ.

Relay 💡: Relay 1 = khóa cửa (dùng chung cho vào và ra), Relay 2 = đèn/còi báo động khi từ chối, Relay 3–4 = dự phòng.

---

## 5. Phần mềm và dữ liệu

### 5.1. Kiến trúc 💡 (chưa chốt)

```
[Thẻ] → [RC522] → [ESP32]    ──WiFi/MQTT──► [CoreIoT]
                     │  ├ OLED, keypad, buzzer        ├ Dashboard (số người, log, nút mở cửa)
                     │  └ Relay → Khóa cửa            └ Lưu telemetry (lịch sử ra/vào)
                     └ Bộ nhớ flash (LittleFS): danh sách thẻ + log chờ gửi
```

- ⚠️ CoreIoT (coreiot.io) theo tìm hiểu ban đầu được xây trên nền ThingsBoard, hỗ trợ MQTT, telemetry, attributes và RPC. **Chưa kiểm chứng** với tài khoản/phiên bản trường dùng.

### 5.2. "Database" đặt ở đâu? ✅ Đã chốt theo giai đoạn

| Giai đoạn | Phương án | Mô tả | Trạng thái |
|---|---|---|---|
| **Giai đoạn 1 (hiện tại)** | **1. ESP32 + CoreIoT** | Danh sách thẻ lưu trên flash ESP32 (kiểm tra nhanh, chạy offline), đồng bộ lên CoreIoT; log ra/vào gửi lên CoreIoT dạng telemetry | ✅ Đã chốt |
| **Giai đoạn cuối** | **2. Có DB riêng cho dự án** | Thêm server + database riêng | ✅ Đã chốt là *sẽ có*; công nghệ cụ thể 💡 chưa chốt |

💡 Đề xuất để giai đoạn cuối chuyển sang DB riêng dễ dàng (chưa chốt):
- Ngay từ giai đoạn 1, giữ cấu trúc dữ liệu thẻ và log như mục 5.3 (đặt tên trường cố định, dạng JSON) để sau này chỉ cần "đổ" sang bảng DB.
- Tách phần code lưu trữ trên ESP32 thành một lớp riêng (vd. `CardStore`) để sau thay nguồn dữ liệu mà không sửa logic quẹt thẻ.
- Ứng viên cho giai đoạn cuối: server Python (FastAPI) hoặc Node.js + SQLite/MySQL/PostgreSQL, hoặc Firebase. Lấy dữ liệu từ CoreIoT (REST API / rule chain) hoặc ESP32 gửi thẳng lên server. ⚠️ Chưa kiểm chứng khả năng xuất dữ liệu của CoreIoT bản trường dùng.

### 5.3. Dữ liệu dự kiến 💡

- **Thẻ:** `uid`, `ma_ban_doc`, `ho_ten`, `trang_thai` (hoạt động/khóa), `ngay_tao`, `vi_tri` (trong/ngoài)
- **Log:** `thoi_gian`, `uid`, `huong` (vào/ra), `ket_qua` (cho phép/từ chối/lý do)
- **Telemetry lên dashboard:** `so_nguoi_hien_tai` (chỉ người có thẻ), `tong_luot_vao_hom_nay`, `tong_luot_ra_hom_nay`, `su_kien_cuoi`

### 5.4. Môi trường lập trình 💡

- Arduino IDE / PlatformIO với framework Arduino cho ESP32
- Thư viện dự kiến: MFRC522, Adafruit SSD1306 (hoặc U8g2), Keypad, PubSubClient (MQTT), ArduinoJson, LittleFS

---

## 6. Luồng hoạt động chính 💡

**Quẹt thẻ:** đọc UID → tra danh sách → hợp lệ & đúng trạng thái (anti-passback) → bật relay ~3 giây, cập nhật số người, ghi log, gửi lên CoreIoT, OLED báo "Mời vào" → không hợp lệ: còi + LED đỏ, OLED báo lỗi, ghi log từ chối.

**Nhập mật khẩu (F2, ✅ đã chốt ý chính):**
1. Nhập 4 ký tự trên keypad (💡 đề xuất: bấm `#` để xác nhận, `*` để xóa nhập lại).
2. Sai → còi + OLED "Sai mật khẩu", ghi log.
3. Đúng → **relay mở khóa ngay** (~3 s), OLED hiện "Mời vào – quẹt thẻ mới để nạp (10 s)" và đếm ngược.
4. Trong 10 s có quẹt thẻ:
   - Thẻ chưa có → lưu vào danh sách, OLED "Đã nạp thẻ", gửi sự kiện lên CoreIoT.
   - Thẻ đã có → OLED "Thẻ đã tồn tại", không lưu.
5. Hết 10 s không có thẻ (hoặc bấm `*`) → về màn hình chờ, **không đếm khách** (log chỉ ghi sự kiện `MAT_KHAU / dung`).

✅ **Không thống kê khách** (đổi ngày 14/12/2026, thay cho "đếm khách riêng" ngày 12/12): khách rất ít, không cần đếm vào/ra. `so_nguoi_hien_tai` chỉ tính người có thẻ. Hạn chế (ghi vào báo cáo): số người trên dashboard không gồm khách do quản lý dẫn vào.

✅ **Dùng chung 1 mật khẩu** cho mở cửa và nạp thẻ. Khách mới luôn có quản lý dẫn đi cùng và quản lý là người nhập mã, khách không biết mã.

❓ Còn vướng (chưa chốt):
- Thẻ mới nạp tính trạng thái "trong" hay "ngoài" (💡 đề xuất: "ngoài", không cộng số người).
- Tên bạn đọc của thẻ mới nhập ở đâu (💡 đề xuất: bổ sung sau trên dashboard / DB giai đoạn cuối).

**Điều khiển từ xa (F3a, F3b ✅):**
- **Bật/tắt relay:** 💡 đề xuất dashboard có công tắc "Giữ cửa mở / Khóa" và một nút "Mở 3 giây".
- **Đổi mật khẩu:** nhập 4 ký tự mới trên dashboard → gửi RPC → ESP32 kiểm tra đúng 4 ký tự số rồi lưu flash, báo lại kết quả lên dashboard.
- 💡 Ngoài ra (chưa chốt): reset số người, khóa thẻ.

---

## 7. Kế hoạch thực hiện

### 7.1. Ưu tiên tính năng cho giai đoạn 1 ✅ Đã chốt

| Mức | Tính năng |
|---|---|
| **Bắt buộc** | F1 quẹt thẻ mở relay · F2 mật khẩu keypad mở khóa + nạp thẻ (10 s) · F4 + F5 đếm người, vào/ra theo đảo trạng thái · F7 OLED · F3 dashboard CoreIoT: số người, log, **F3a bật/tắt relay**, **F3b đổi mật khẩu keypad** ✅ |
| **Nên có** (nếu kịp) | F8 buzzer/LED · chống quẹt đúp 5 s · F12 reset số người · F9 khóa/xóa thẻ từ dashboard · F13 khóa keypad khi sai nhiều lần (chuyển lên từ giai đoạn cuối, 16/12/2026) |
| **Để giai đoạn cuối** | F11 đồng bộ lại log khi có mạng · F7 phần tên/MSSV từ thẻ sinh viên Bách Khoa · DB riêng + server |

### 7.2. Lịch giai đoạn 1 (13/12 – 19/12/2026) ✅ Đã chốt

| Ngày | Việc | Kết quả cuối ngày |
|---|---|---|
| T1 – 13/12 | Xác định board, kiểm tra đủ linh kiện; cài môi trường; test riêng RC522, OLED, keypad, relay | Mỗi module chạy độc lập |
| T2 – 14/12 | F1: quẹt thẻ → relay; lưu danh sách thẻ trên flash; F5 đảo trạng thái + đếm người | Demo offline quẹt thẻ, đếm đúng |
| T3 – 15/12 | F2: nạp thẻ bằng keypad + giao diện OLED (+ buzzer/LED nếu kịp) | Demo offline đủ tính năng phần cứng |
| T4 – 16/12 | CoreIoT: tạo thiết bị, gửi telemetry qua MQTT, dựng dashboard | Thấy số người + log trên dashboard |
| T5 – 17/12 | RPC từ dashboard: bật/tắt relay, đổi mật khẩu keypad (+ reset số người, khóa thẻ nếu kịp) | Điều khiển từ xa được |
| T6 – 18/12 | Kiểm thử tổng thể, sửa lỗi, lắp mô hình, quay video demo dự phòng | Bảng kết quả kiểm thử, video |
| T7 – 19/12 | Viết báo cáo **theo mẫu của trường**, slide | Nộp giai đoạn 1 |

> Làm cá nhân nên các ngày chạy tuần tự, không chia song song. Có thể viết dần báo cáo mỗi tối (chụp ảnh, ghi kết quả test) để T7 nhẹ hơn 💡.
>
> **Tiến độ thực tế:**
> - 14/12/2026: nạp được code vào ESP32 30 pin qua cổng `/dev/cu.usbserial-A5069RR4`. test02 (RC522) **chưa đạt**: chân SPI phía ESP32 tốt (loopback 5/5), nghi lỗi ở module RC522 (mối hàn / dây SCK, GND / module hỏng). Việc tiếp theo: hàn lại RC522; làm test03 (keypad) ở buổi sau.
>
> - 14/12/2026 (sau): **đạt test01, test03, test04**; test02, test05 còn vướng RC522. Đã viết **firmware chính** `firmware/thu_vien_access/` (F1, F2, F3a, F3b, F4, F5, F7, F8, F12 + khóa/xóa thẻ) – biên dịch được, đã nạp chạy offline trên ESP32 30 pin. Chưa kiểm chứng: quẹt thẻ, CoreIoT. Xem `HUONG_DAN_FIRMWARE.md`.
>
> - 14/12/2026 (tối): đã **hàn lại RC522, đọc thẻ được**. 6 thông số phần cứng giữ mặc định (OLED SSD1306 địa chỉ 0x3C, relay kích mức thấp, buzzer chủ động, thứ tự chân keypad như bảng). Firmware chính **chạy offline đúng**: nạp thẻ bằng `1234#`, quẹt vào/ra, đếm người. Đã điền WiFi + token, OLED hiện `WC`, tức là **đã kết nối CoreIoT**. Vậy đã xong khối việc T2, T3 và phần kết nối của T4 sớm hơn lịch. Việc tiếp theo: dựng dashboard và thử lệnh RPC (T4–T5).
>
> - 14/12/2026 (khuya): thêm chế độ đổi mật khẩu bằng keypad (công tắc "Cho phép đổi mã" + `0000`), đã thử **đổi mã được**. **Đã dựng xong dashboard CoreIoT**. Đã sửa lỗi bảng lịch sử: do widget gộp dữ liệu và cột `su_kien` để nhãn mặc định "Temperature". Vậy T4, T5 xong sớm. Còn lại: kiểm thử tổng thể (T6), video demo, báo cáo.
>
> - 16/12/2026: F8, F12 đã có sẵn trong firmware. Làm lại F9 bằng nút bấm (chọn thẻ → khóa/mở/xóa), viết mới F13. Biên dịch được, **chưa nạp, chưa chạy thử** (ESP32 chưa cắm vào máy).
>
> - 16/12/2026 (sau): đã nạp F9, F13; **kiểm thử đạt**, trừ lỗi quẹt thẻ đã có trong 10 s nạp thẻ. Đã sửa và thêm phần tự khởi động lại RC522 khi bị reset. Đã nạp, thử lại **quẹt được bình thường**. Phần tự khởi động lại RC522 chưa có dịp kiểm chứng riêng.
>
> Nguyên tắc: nếu một ngày bị trễ, cắt tính năng "Nên có" trước, không cắt "Bắt buộc".

### 7.3. Giai đoạn cuối (hạn chưa xác định) ✅ đã chốt sẽ có DB riêng

| Việc | Kết quả |
|---|---|
| Xây DB riêng + server, chuyển dữ liệu thẻ/log từ ESP32/CoreIoT sang | Hệ thống có DB riêng |
| Bổ sung các tính năng "Để giai đoạn cuối" ở mục 7.1 | Hệ thống hoàn chỉnh |
| (Tùy chọn) trang web quản lý bạn đọc | — |

---

## 8. Rủi ro 💡

| Rủi ro | Cách giảm |
|---|---|
| Mua nhầm thẻ 125 kHz | Đã chốt loại thẻ: chỉ mua MIFARE Classic 1K / NTAG213/215 (13,56 MHz) |
| Board không đủ GPIO trống | Xem sơ đồ chân trước; dự phòng IO expander PCF8574 cho keypad |
| Nhiễu khi relay đóng/cắt làm ESP32 reset | Giai đoạn 1 relay chỉ kéo LED/đèn nhỏ nên rủi ro thấp; giai đoạn cuối lắp khóa thật thì dùng nguồn riêng, diode, tụ lọc |
| Quẹt nhầm / quên quẹt ra làm sai số đếm (do chọn phương án B) | Chống quẹt đúp, reset cuối ngày, sửa tay trên dashboard (mục 4) |
| Mạng trường chặn MQTT | Dự phòng hotspot điện thoại khi demo |

---

## 9. Câu hỏi mở cần chốt ❓

1. ~~Phân biệt vào/ra theo phương án nào?~~ → ✅ Phương án B (12/12/2026)
2. ~~Board?~~ → ✅ ESP32 30 pin (16/12/2026)
3. ~~Loại thẻ?~~ → ✅ Chỉ 13,56 MHz, không hỗ trợ điện thoại (12/12/2026)
4. ~~"Database" theo phương án nào?~~ → ✅ Giai đoạn 1: phương án 1; giai đoạn cuối: có DB riêng (12/12/2026)
5. ~~Khóa thật hay mô hình?~~ → ✅ Giai đoạn 1 dùng relay + LED/đèn; khóa thật để giai đoạn cuối (12/12/2026)
6. ~~Deadline giai đoạn 1?~~ → ✅ ~19/12/2026. Còn mở: hạn giai đoạn cuối. ✅ Làm cá nhân (12/12/2026)
7. ~~Yêu cầu riêng của giảng viên?~~ → ✅ Không có tính năng bắt buộc thêm; mẫu báo cáo bổ sung khi đến lúc viết (12/12/2026)
8. ~~Tách mã khách / mã quản lý?~~ → ✅ Giữ 1 mã; khách luôn có quản lý dẫn, quản lý nhập mã (12/12/2026)
9. ~~Đếm khách thế nào?~~ → ✅ ~~Đếm riêng "lượt khách hôm nay" (12/12/2026)~~ → **Bỏ thống kê khách** (14/12/2026)
10. ~~Chốt mức ưu tiên và lịch 7 ngày?~~ → ✅ Chốt như mục 7.1, 7.2 (12/12/2026)

**Còn thiếu thông tin:** hạn giai đoạn cuối · mẫu báo cáo (bổ sung khi viết)

---

## 10. Nhật ký chốt

| Ngày | Nội dung đã chốt |
|---|---|
| 12/12/2026 | Đề tài, bài toán, danh sách linh kiện chính, 3 tính năng F1–F3 (theo mô tả ban đầu) |
| 12/12/2026 | Phân biệt vào/ra: phương án B, một đầu đọc RC522, đảo trạng thái theo thẻ |
| 12/12/2026 | Loại thẻ: chỉ 13,56 MHz (MIFARE Classic 1K / NTAG213/215); không 125 kHz; không hỗ trợ điện thoại |
| 12/12/2026 | Database: giai đoạn 1 dùng ESP32 + CoreIoT; giai đoạn cuối sẽ có DB riêng cho dự án (công nghệ chưa chốt) |
| 12/12/2026 | Hạn giai đoạn 1: trong 1 tuần (~19/12/2026); hạn 2 báo sau |
| 12/12/2026 | Thêm/sửa tính năng: F2 nhập đúng mật khẩu → mở khóa ngay + cửa sổ nạp thẻ 10 s (không có thẻ thì chỉ mở khóa, cho khách mời); F3a bật/tắt relay từ CoreIoT; F3b đổi mật khẩu keypad từ CoreIoT (đưa lên mức Bắt buộc của giai đoạn 1) |
| 12/12/2026 | Giữ 1 mật khẩu keypad chung; khách có quản lý dẫn đi cùng nên không cần tách mã |
| 12/12/2026 | Khách mở bằng mật khẩu: đếm riêng `luot_khach_hom_nay`, không cộng vào số người đang trong thư viện (**đã thay** ngày 14/12) |
| 12/12/2026 | Chốt mức ưu tiên tính năng và lịch 7 ngày (mục 7.1, 7.2) |
| 12/12/2026 | Làm cá nhân |
| 12/12/2026 | Giảng viên không yêu cầu thêm tính năng; mẫu báo cáo sẽ gửi sau |
| 12/12/2026 | Đã có bộ ESP32 Basic Starter Kit (relay 2 kênh, OLED, buzzer, LED, breadboard, dây) |
| 12/12/2026 | Demo khóa cửa giai đoạn 1: relay + LED/đèn; khóa điện từ thật để giai đoạn cuối |
| 14/12/2026 | Cấu hình phần cứng `config.h` giữ mặc định: SSD1306 @0x3C, relay kích mức thấp, buzzer chủ động, chân keypad hàng 32,33,25,26, cột 27,14,13 (theo kết quả test) |
| 14/12/2026 | F3b đổi mật khẩu: công tắc "Cho phép đổi mã" trên CoreIoT; khi bật, bấm `0000` trên keypad → OLED hiện nhập mã mới → bấm 4 số tự lưu; khi tắt thì không đổi được |
| 14/12/2026 | **Bỏ thống kê khách** (vào lẫn ra): mật khẩu đúng chỉ mở cửa + cửa sổ nạp thẻ 10 s; bỏ `luot_khach_hom_nay` khỏi firmware và dashboard |
| 16/12/2026 | Giai đoạn 1 làm cả F8, F9, F12, F13 |
| 16/12/2026 | F7 phần tên/MSSV để giai đoạn 2: cần xin nhà trường thông tin về định dạng mã thẻ sinh viên Bách Khoa để suy ra tên, MSSV. ⚠️ Chưa kiểm chứng thẻ có cho đọc các thông tin này không |
| 16/12/2026 | Board: **chỉ dùng ESP32 30 pin** cho toàn bộ đồ án, kèm module relay rời |
