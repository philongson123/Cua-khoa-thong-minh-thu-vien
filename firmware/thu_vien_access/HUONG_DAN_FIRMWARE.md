# Hướng dẫn firmware chính – giai đoạn 1

> Trạng thái (16/12/2026): ✅ Biên dịch được cho ESP32 30 pin (board duy nhất của đồ án). ✅ Đã thử: nạp thẻ, quẹt vào/ra, đếm người chạy đúng khi offline; kết nối CoreIoT thành công (OLED hiện `WC`).
> ✅ Đã chốt: `config.h` giữ mặc định (SSD1306 @0x3C, relay kích mức thấp, buzzer chủ động, chân keypad như bảng).
> ✅ Đã thử (14/12/2026): dashboard CoreIoT đã dựng xong; đổi mật khẩu bằng keypad (công tắc + `0000`) chạy được.
> Các tính năng đã thử đạt ngày 16/12/2026, gồm cả bản sửa lỗi quẹt thẻ đã có trong lúc nạp thẻ. ⚠️ **Chưa kiểm chứng riêng:** tự khởi động lại RC522 khi bị reset; tự đưa số người về 0 khi sang ngày mới. Các mục ghi 💡 là đề xuất, chưa chốt.

---

## 1. Cấu trúc file

| File | Nội dung |
|---|---|
| `thu_vien_access.ino` | Chương trình chính: quẹt thẻ, keypad, OLED, relay, xử lý lệnh từ dashboard |
| `config.h` | Bảng chân, loại OLED, mức kích relay, các mốc thời gian |
| `secrets.h` | Tên/mật khẩu WiFi, token CoreIoT (**không chia sẻ file này**, đã chặn trong `.gitignore`) |
| `secrets.example.h` | Bản mẫu của `secrets.h`, không có thông tin thật |
| `CardStore.h/.cpp` | Lưu danh sách thẻ, mật khẩu, số liệu trong ngày vào flash (NVS) – mất điện không mất |
| `CoreIoT.h/.cpp` | WiFi + MQTT tới CoreIoT, nhận lệnh RPC |

Không cần cài thêm thư viện: MQTT và JSON dùng bản có sẵn trong gói ESP32.

💡 Thay đổi so với kế hoạch: lưu dữ liệu bằng **NVS (thư viện Preferences)** thay cho LittleFS vì gọn hơn cho dữ liệu nhỏ. Lớp `CardStore` tách riêng để giai đoạn cuối thay bằng DB riêng.

---

## 2. Trước khi nạp

1. Mở `thu_vien_access.ino` bằng Arduino IDE (các file khác tự hiện thành tab).
2. **`config.h`:**
   - `OLED_SH1106`, `OLED_ADDR`, `RELAY_ACTIVE_LOW`, `BUZZER_PASSIVE`: sửa theo kết quả test01–04. Mặc định: SSD1306, 0x3C, relay kích mức thấp, buzzer chủ động.
   - Nếu keypad ở test03 phải đổi thứ tự chân, chép lại thứ tự đó vào `KEYPAD_ROWS_PINS` / `KEYPAD_COLS_PINS`.
3. **`secrets.h`:** nếu chưa có (vừa tải từ GitHub về), chép `secrets.example.h` thành `secrets.h`. Điền WiFi và token (mục 4). Để nguyên giá trị mẫu thì máy **chạy offline** (vẫn quẹt thẻ, nhập mã, đếm người bình thường).
4. Tools → Board → **ESP32 Dev Module**.
5. Firmware chiếm khoảng 83% bộ nhớ chương trình. Nếu sau này báo hết chỗ: Tools → Partition Scheme → **Huge APP (3MB No OTA)**.

---

## 3. Cách dùng

| Thao tác | Kết quả |
|---|---|
| Quẹt thẻ đã nạp, đang ở "ngoài" | Relay mở 3 s, OLED "MOI VAO", số người +1 |
| Quẹt lại thẻ đó (sau 5 s) | Relay mở 3 s, OLED "TAM BIET", số người −1 |
| Quẹt thẻ lạ / thẻ bị khóa | LED đỏ, bíp dài, OLED "THE LA" / "THE BI KHOA" |
| Bấm 4 số + `#` (mặc định **1234**) | Đúng: relay mở ngay, OLED "MOI VAO – Quet the moi de nap", đếm ngược 10 s |
| … trong 10 s quẹt thẻ mới | Lưu thẻ (trạng thái "ngoài", không cộng số người), OLED "DA NAP THE" |
| … trong 10 s quẹt thẻ đã có | OLED "THE DA CO", không lưu, đóng cửa sổ nạp thẻ. Khoảng 2 s sau quẹt lại được bình thường |
| … hết 10 s hoặc bấm `*` | Về màn hình chờ, **không đếm khách** (✅ đã chốt 14/12/2026) |
| Bấm `*` khi đang nhập mã | Xóa mã đang nhập; bấm `*` lần nữa để thoát |
| Sai mật khẩu | LED đỏ, bíp dài, OLED "SAI MA – Con x lan thu" |
| Sai **5 lần liên tiếp** (F13) | Khóa keypad **60 s**, OLED "KHOA PHIM" và đếm ngược. Quẹt thẻ vẫn dùng được. Bấm đúng mã một lần thì đếm lại từ đầu |

💡 F13 đề xuất (chưa chốt): 5 lần và 60 s, sửa ở `SO_LAN_SAI_TOI_DA`, `THOI_GIAN_KHOA_PHIM_MS` trong `config.h`. Hạn chế: rút điện cắm lại thì hết khóa.

| Đổi mật khẩu | Kết quả |
|---|---|
| **Đổi mật khẩu bằng keypad (F3b)**: bật công tắc "Cho phép đổi mã" trên dashboard → bấm `0000` | OLED "NHAP MA MOI (4 so)" (không cần `#`) |
| … bấm 4 số mã mới | Tự lưu, OLED "DA DOI MA"; dashboard ghi sự kiện `DOI_MA / thanh_cong` (không gửi mã lên mạng) |
| … bấm `*` hoặc 20 s không bấm phím | Hủy, giữ mã cũ |
| Công tắc "Cho phép đổi mã" đang tắt mà bấm `0000#` | Xử lý như mật khẩu thường → "SAI MA" |

Góc phải trên OLED: `W` = có WiFi, `C` = đã kết nối CoreIoT, `M` = đang giữ cửa mở từ dashboard, `D` = đang cho phép đổi mã.

✅ Đã chốt (14/12/2026): đổi mật khẩu bằng keypad, chỉ khi công tắc trên CoreIoT bật; bấm `0000` để vào, bấm đủ 4 số là tự lưu.
💡 Đề xuất (chưa chốt): mã mới không được là `0000`; công tắc giữ bật tới khi được tắt (không tự tắt sau khi đổi); mất điện/khởi động lại thì công tắc về **tắt**; lệnh RPC `setPassword` vẫn giữ để dự phòng.

💡 Đề xuất (chưa chốt): quẹt thẻ đã có trong cửa sổ nạp thẻ thì kết thúc cửa sổ.

Màn hình chờ hiện số người đang trong và `Vao: x  Ra: y` của hôm nay.

---

## 4. Kết nối CoreIoT

⚠️ Thông số dưới đây lấy từ các dự án sinh viên dùng CoreIoT (nền ThingsBoard), **chưa đối chiếu tài liệu chính thức**: máy chủ `app.coreiot.io`, cổng `1883`, đăng nhập bằng **Access token** của device.

1. Đăng nhập `app.coreiot.io` → **Devices** → thêm device mới (vd. `cong-thu-vien`).
2. Mở device → **Copy access token** → dán vào `COREIOT_TOKEN` trong `secrets.h`.
3. Nạp code. Serial in `[COREIOT] da ket noi`, OLED hiện `WC`.
4. Vào tab **Latest telemetry** của device, phải thấy các khóa ở mục 5.

### 4.1. Dữ liệu gửi lên (telemetry)

| Khóa | Ý nghĩa |
|---|---|
| `so_nguoi_hien_tai` | Số người có thẻ đang trong thư viện |
| `luot_vao_hom_nay`, `luot_ra_hom_nay` | Lượt vào/ra trong ngày |
| `cua_mo`, `giu_cua_mo` | Cửa đang mở / đang giữ mở từ dashboard |
| `khoa_phim` | Keypad đang bị khóa vì sai nhiều lần (F13) |
| `the_dang_chon` | Thẻ đang chọn để khóa/xóa, ví dụ `2/5 4A:3F:B2:1C (dang dung)` (F9) |
| `cho_phep_doi_ma` | Công tắc "Cho phép đổi mã" đang bật hay tắt |
| `so_the`, `dau_doc_ok` | Số thẻ đã nạp, đầu đọc có hoạt động không |
| `su_kien`, `uid`, `ket_qua` | Mỗi sự kiện: `VAO`, `RA`, `TU_CHOI`, `NAP_THE`, `MAT_KHAU`, `DOI_MA`, `KHOA_PHIM`, `MO_PHIM`, `KHOA_THE`, `MO_THE`, `XOA_THE`, `RPC`, `RESET_NGAY` |

Thuộc tính (attributes): `so_the`, `danh_sach_the` (UID, trong/ngoài, hoạt động/khóa).
Gửi khi có sự kiện và định kỳ 30 s. **Không bao giờ gửi mật khẩu lên.**

### 4.2. Lệnh từ dashboard (RPC)

| Method | Params | Tác dụng |
|---|---|---|
| `setValue` / `setRelay` | `true` / `false` | **F3a** Giữ cửa mở / khóa lại (dùng cho widget công tắc) |
| `getValue` / `getRelay` | – | Trả trạng thái giữ cửa |
| `openDoor` | – | Mở cửa 3 s |
| `setDoiMa` / `getDoiMa` | `true` / `false` | **F3b** Bật/tắt cho phép đổi mã bằng keypad (công tắc thứ 2) |
| `setPassword` | `"5678"` hoặc `{"password":"5678"}` | **F3b** Đổi mật khẩu keypad (đúng 4 chữ số) |
| `resetCount` | – | Đưa số người, lượt vào/ra về 0 |
| `blockCard` | `{"uid":"4A:3F:B2:1C","block":true}` | Khóa / mở khóa thẻ |
| `deleteCard` | `{"uid":"4A:3F:B2:1C"}` | Xóa thẻ |
| `theTiep` / `theTruoc` | – | **F9** Chọn thẻ kế tiếp / trước đó |
| `khoaTheChon` / `moTheChon` | – | **F9** Khóa / mở lại thẻ đang chọn |
| `xoaTheChon` | – | **F9** Xóa thẻ đang chọn (phải khóa trước) |
| `unlockKeypad` | – | **F13** Mở khóa keypad sớm |
| `getState` | – | Trả toàn bộ trạng thái |

### 4.3. Dashboard 💡 (đề xuất, chưa chốt)

✅ 14/12/2026: dữ liệu đã hiện ở tab **Latest telemetry** của device.

**Tạo dashboard:** Dashboards → **+** → Create new dashboard → đặt tên `Thu vien` → mở → **Edit** (cây bút) → **Add widget**. Mỗi widget: chọn nhóm widget → chọn loại → ở phần **Datasource** chọn device của hệ thống → chọn khóa (key) → Add. Xong bấm **Save** (dấu ✓).

| # | Nhóm → loại widget | Cấu hình |
|---|---|---|
| 1 | Cards → **Value card** (hoặc Simple card) | key `so_nguoi_hien_tai`, tiêu đề "Đang trong thư viện" |
| 2 | Cards → Value card ×2 | `luot_vao_hom_nay`, `luot_ra_hom_nay` |
| 3 | Tables → **Timeseries table** | keys `su_kien`, `uid`, `ket_qua`; khung thời gian "Last 1 day" – lịch sử ra/vào |
| 4 | Control widgets → **Switch control** (bản mới: **Single switch**) | Lấy trạng thái: RPC `getValue`; bật/tắt: RPC `setValue` – giữ cửa mở (F3a) |
| 5 | Control widgets → **Command button** / **RPC button** | method `openDoor`, params `{}` – mở cửa 3 s |
| 6 | Control widgets → **Switch control** (công tắc thứ 2) | Lấy trạng thái: RPC `getDoiMa`; bật/tắt: RPC `setDoiMa` – "Cho phép đổi mã" (F3b) |
| 7 | Control widgets → **Command button** | method `resetCount` – đưa số người về 0 |
| 8 | Cards → Value card | key `the_dang_chon` – "Thẻ đang chọn" (F9) |
| 9 | **Command button** ×5 | `theTruoc`, `theTiep`, `khoaTheChon`, `moTheChon`, `xoaTheChon` (F9) |
| 10 | **Command button** | `unlockKeypad` – mở khóa keypad (F13) |

Tài khoản CoreIoT đang dùng không có widget "RPC debug terminal" (kiểm tra 14/12/2026), nên bỏ cách gõ lệnh.

Widget điều khiển (4–6) cần datasource là device (target device), không phải key telemetry. Firmware nhận được cả `5678` dạng số lẫn `"5678"` dạng chuỗi.

⚠️ Tên nhóm/loại widget theo giao diện ThingsBoard; chưa kiểm chứng trên tài khoản CoreIoT đang dùng, có thể khác tên một chút.

---

## 5. Reset cuối ngày

Khi có WiFi, máy lấy giờ Việt Nam từ Internet. Sang ngày mới: mọi thẻ về "ngoài", lượt vào/ra về 0. Không có WiFi thì không tự reset (dùng `resetCount` từ dashboard).

---

## 6. Chưa làm (để giai đoạn cuối, theo kế hoạch)

- Lưu log khi mất mạng rồi gửi bù (F11) – hiện mất mạng thì sự kiện chỉ in ra Serial.
- Hiện tên/MSSV bạn đọc từ thẻ sinh viên (phần còn lại của F7, ✅ để giai đoạn 2).
- DB riêng, gắn tên bạn đọc cho thẻ.
