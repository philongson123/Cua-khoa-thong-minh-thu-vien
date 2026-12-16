# Bảng kiểm thử tổng thể – giai đoạn 1

> Đề tài HK261-DAGD1-552 – Hệ thống kiểm soát bạn đọc ra, vào thư viện
> Firmware: `firmware/thu_vien_access/` · Board: ESP32 30 pin · Ngày chạy: ……/12/2026
> 💡 Danh sách ca kiểm thử: đề xuất, chưa chốt. Cột "Kết quả thực tế" và "Đạt" điền khi chạy.
> ✅ Không thống kê khách (chốt 14/12/2026).
> **Kết quả 16/12/2026 (đánh giá chung):** các ca đã thử đều đạt, trừ lỗi quẹt thẻ đã có trong lúc nạp thẻ. Đã sửa và nạp lại; thử lại **C9 đạt** (quẹt lại được sau khi nạp trùng thẻ). C10 chờ xác nhận. Kết quả từng ca điền vào bảng.

**Chuẩn bị:**
- Mật khẩu đang là `1234`.
- Có 2 thẻ đã nạp (gọi là thẻ A, thẻ B) và 1 thẻ chưa nạp (thẻ C).
- Dashboard mở sẵn. Số người đã reset về 0 (nút `resetCount`).
- Nếu muốn xem log thì mở Serial Monitor ở tốc độ 115200.

Ký hiệu: ✅ Đạt · ❌ Không đạt · ➖ Không chạy được

## A. Khởi động

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| A1 | Cấp điện / bấm nút EN | OLED hiện "SAN SANG", sau đó hiện màn hình chờ "Dang trong TV: 0" | | |
| A2 | Chờ khoảng 10 s | Góc phải OLED hiện `WC`, có giờ HH:MM | | |
| A3 | Rút điện, cắm lại | Danh sách thẻ, mật khẩu, số người **giữ nguyên** như trước khi rút | | |

## B. Quẹt thẻ vào / ra (F1, F5)

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| B1 | Quẹt thẻ A | Relay đóng 3 s, LED xanh, bíp ngắn, OLED "MOI VAO", số người = 1 | | |
| B2 | Quẹt lại thẻ A ngay (dưới 5 s) | Không có gì xảy ra (chống quẹt đúp) | | |
| B3 | Chờ hơn 5 s, quẹt thẻ A | OLED "TAM BIET", relay mở 3 s, số người = 0 | | |
| B4 | Quẹt thẻ A rồi thẻ B | Số người = 2 | | |
| B5 | Quẹt thẻ C (chưa nạp) | LED đỏ, bíp dài, OLED "THE LA", relay **không** mở, số người không đổi | | |
| B6 | Đưa thẻ 125 kHz (nếu có) | Không đọc được, không có gì xảy ra | | |

## C. Mật khẩu và nạp thẻ (F2)

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| C1 | Bấm `9999#` | OLED "SAI MA", LED đỏ, relay không mở | | |
| C2 | Bấm `12` rồi chờ hơn 10 s | Tự thoát về màn hình chờ | | |
| C3 | Bấm `12*` | Xóa mã đang nhập | | |
| C4 | Bấm `1234#`, trong 10 s quẹt thẻ C | Relay mở ngay, OLED "DA NAP THE", số thẻ +1, số người không đổi | | |
| C5 | Quẹt thẻ C | OLED "MOI VAO", số người +1 | | |
| C6 | Bấm `1234#`, trong 10 s quẹt thẻ A (đã có) | OLED "THE DA CO", không nạp | | |
| C7 | Bấm `1234#`, chờ hết 10 s | Relay mở 3 s rồi đóng, hết 10 s tự về màn hình chờ; số người, lượt vào/ra **không đổi** | | |
| C8 | Bấm `1234#` rồi `*` | Về màn hình chờ ngay, số liệu không đổi | | |
| C9 | Ngay sau C6, nhấc thẻ A ra, chờ khoảng 3 s, quẹt lại thẻ A | Quẹt được bình thường: OLED "MOI VAO" hoặc "TAM BIET", cửa mở | Quẹt lại được (16/12/2026) | ✅ |
| C10 | Quẹt thẻ A để vào, bấm ngay `1234#`, quẹt lại thẻ A | OLED "THE DA CO" (không im lặng), số người không đổi | | |

## D. Dashboard CoreIoT (F3, F4)

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| D1 | Quẹt thẻ vào/ra | Ô số người trên dashboard đổi trong vài giây, bảng lịch sử thêm 1 dòng `VAO` / `RA` đúng mã thẻ | | |
| D2 | Thao tác C7 | Lịch sử có dòng `MAT_KHAU / dung`, các ô số không đổi | | |
| D3 | Bấm nút mở cửa (`openDoor`) | Relay mở 3 s, OLED "MO TU XA" | | |
| D4 | Gạt công tắc giữ cửa **bật** | Relay đóng và giữ, OLED có chữ `M` | | |
| D5 | Gạt công tắc giữ cửa **tắt** | Relay nhả, mất chữ `M` | | |
| D6 | Bấm nút `resetCount` | Số người, lượt vào/ra về 0 trên OLED và dashboard | | |
| D7 | Tắt WiFi phát (hoặc rút router) 1 phút | OLED hiện `--`, quẹt thẻ **vẫn** mở cửa, đếm người bình thường | | |
| D8 | Bật lại WiFi | Tự kết nối lại `WC`, dashboard cập nhật số mới | | |

## E. Đổi mật khẩu (F3b)

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| E1 | Công tắc "Cho phép đổi mã" **tắt**, bấm `0000#` | OLED "SAI MA", không vào chế độ đổi mã | | |
| E2 | Gạt công tắc **bật** | OLED "CHO DOI MA", góc phải có chữ `D` | | |
| E3 | Bấm `0000` | OLED "NHAP MA MOI (4 so)" và **giữ nguyên** màn hình này (tối đa 20 s nếu không bấm) | | |
| E4 | Bấm `5678` | OLED "DA DOI MA", lịch sử có `DOI_MA / thanh_cong` | | |
| E5 | Bấm `5678#` / `1234#` | `5678#` mở cửa / `1234#` báo "SAI MA" | | |
| E6 | Bấm `0000` rồi `*` | "HUY DOI MA", mã cũ giữ nguyên | | |
| E7 | Bấm `0000`, chờ hơn 20 s | "HET GIO", mã cũ giữ nguyên | | |
| E8 | Bấm `0000` rồi `0000` | "MA KHONG HOP LE", mã cũ giữ nguyên | | |
| E9 | Đổi lại về `1234`, gạt công tắc **tắt** | Mất chữ `D` | | |

## F. Khóa / xóa thẻ, reset cuối ngày

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| F1 | Bấm nút Thẻ tiếp tới khi hiện UID thẻ B, bấm Khóa thẻ, quẹt thẻ B | Ô thẻ đang chọn ghi "(bi khoa)"; OLED "THE BI KHOA", relay không mở | | |
| F2 | Reset cuối ngày: để máy chạy qua 0:00 (hoặc bỏ qua, ghi ➖) | Số liệu ngày về 0, mọi người chuyển "ngoài" | | |
| F3 | Chọn thẻ B, bấm Mở thẻ, quẹt thẻ B | Thẻ B dùng lại bình thường | | |
| F4 | Chọn thẻ C đang dùng, bấm Xóa thẻ | Không xóa, lịch sử ghi `XOA_THE / phai_khoa_truoc` | | |
| F5 | Khóa thẻ C, bấm Xóa thẻ, quẹt thẻ C | Số thẻ −1; OLED "THE LA" | | |

## G. Khóa keypad khi sai nhiều lần (F13)

| Mã | Bước thực hiện | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|
| G1 | Bấm `9999#` 4 lần, rồi `1234#` | Cửa mở; số lần sai đếm lại từ đầu | | |
| G2 | Bấm `9999#` 5 lần | OLED "KHOA PHIM", đếm ngược 60 s, bấm phím không có tác dụng | | |
| G3 | Trong lúc keypad khóa, quẹt thẻ A | Cửa vẫn mở bình thường | | |
| G4 | Chờ hết 60 s, bấm `1234#` | OLED "MO PHIM", sau đó mã đúng mở được cửa | | |
| G5 | Làm lại G2, bấm nút Mở khóa keypad trên dashboard | Keypad dùng được ngay | | |

## Tổng hợp

| Nhóm | Số ca | Đạt | Không đạt | Ghi chú |
|---|---|---|---|---|
| A – Khởi động | 3 | | | |
| B – Quẹt thẻ | 6 | | | |
| C – Mật khẩu, nạp thẻ | 10 | | | |
| D – Dashboard | 8 | | | |
| E – Đổi mật khẩu | 9 | | | |
| F – Khóa thẻ, reset ngày | 5 | | | |
| G – Khóa keypad | 5 | | | |
| **Tổng** | **46** | | | |
