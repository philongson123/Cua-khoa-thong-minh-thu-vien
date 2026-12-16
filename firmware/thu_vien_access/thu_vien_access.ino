// ============================================================================
//  HE THONG KIEM SOAT BAN DOC RA, VAO THU VIEN - firmware giai doan 1
//  De tai HK261-DAGD1-552
//
//  Tinh nang (theo KE_HOACH_DO_AN.md):
//   F1  Quet the RC522: the co trong danh sach -> mo relay
//   F5  Mot dau doc, dao trang thai: the dang "ngoai" -> VAO, dang "trong" -> RA
//   F2  Nhap dung mat khau 4 so + '#': mo khoa ngay + 10 s de nap the moi;
//       khong quet the -> chi mo cua (khach do quan ly dan vao, khong thong ke)
//   F4  Dem so nguoi dang trong thu vien, luot vao/ra trong ngay
//   F7  Hien thi OLED; F8 buzzer + LED
//   F3  CoreIoT: telemetry, bat/tat relay (F3a), doi mat khau (F3b), lenh khac
//   F3b Doi mat khau bang keypad: cong tac "cho phep doi ma" tren dashboard bat
//       -> bam 0000 -> OLED "NHAP MA MOI" -> bam 4 so -> tu luu
//   F9  Khoa / mo / xoa the tu dashboard (chon the bang nut, hoac gui kem UID)
//   F12 Reset so lieu cuoi ngay (can WiFi de lay gio) hoac tu dashboard
//   F13 Sai mat khau nhieu lan lien tiep -> tam khoa keypad
//
//  Cau hinh: config.h (chan, phan cung), secrets.h (WiFi, token).
//  Huong dan: HUONG_DAN_FIRMWARE.md
// ============================================================================

#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <time.h>
#include "cJSON.h"
#include "config.h"
#include "secrets.h"
#include "CardStore.h"
#include "CoreIoT.h"

// ---------------- OLED ----------------
#if OLED_SH1106
#include <Adafruit_SH110X.h>
Adafruit_SH1106G oled(128, 64, &Wire, -1);
#define OLED_TRANG SH110X_WHITE
#define OLED_DEN   SH110X_BLACK
#define OLED_BEGIN() oled.begin(OLED_ADDR, true)
#else
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
#define OLED_TRANG SSD1306_WHITE
#define OLED_DEN   SSD1306_BLACK
#define OLED_BEGIN() oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)
#endif

// ---------------- Doi tuong ----------------
CardStore kho;
CoreIoT iot;
MFRC522 rfid(PIN_RC_SS, PIN_RC_RST);
char banPhim[4][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'},{'*','0','#'}};
Keypad keypad(makeKeymap(banPhim), (byte *)KEYPAD_ROWS_PINS, (byte *)KEYPAD_COLS_PINS, 4, 3);

// ---------------- Trang thai ----------------
enum CheDo { CHO, NHAP_MA, NAP_THE, DOI_MA };
CheDo cheDo = CHO;
String maNhap;
uint32_t lanBamCuoi = 0, hanNapThe = 0;

int soLanSai = 0;            // F13: so lan sai mat khau lien tiep
bool khoaPhim = false; uint32_t hanKhoaPhim = 0;
int viTriChon = -1;          // F9: the dang chon tren dashboard, -1 = chua chon

bool cuaDangMo = false, giuCuaMo = false;
bool choPhepDoiMa = false;   // cong tac tren dashboard; mat dien -> tat
uint32_t hanDongCua = 0;

uint8_t uidCuoi[10]; uint8_t lenCuoi = 0; uint32_t lucQuetCuoi = 0;
uint32_t chongDupMs = CHONG_QUET_DUP_MS;

String tb1, tb2; uint32_t hanThongBao = 0;
bool oledOk = false, rc522Ok = false, coWifi = false, mqttTruoc = false;
uint32_t lanVeCuoi = 0, lanGuiCuoi = 0, lanKiemNgay = 0, lanThuRc522 = 0;
uint32_t hetBip = 0, hetLedDo = 0;

// ============================================================================
//  Phan cung: relay, buzzer, LED
// ============================================================================
void capNhatRelay() {
  bool dong = cuaDangMo || giuCuaMo;   // relay dong = cua mo
  digitalWrite(PIN_RELAY, (dong != RELAY_ACTIVE_LOW) ? HIGH : LOW);
  digitalWrite(PIN_LED_XANH, dong ? HIGH : LOW);
}

void moCua() {
  cuaDangMo = true;
  hanDongCua = millis() + THOI_GIAN_MO_CUA_MS;
  capNhatRelay();
}

void bip(uint32_t ms) {
#if BUZZER_PASSIVE
  tone(PIN_BUZZER, 2000);
#else
  digitalWrite(PIN_BUZZER, HIGH);
#endif
  hetBip = millis() + ms;
}
void bipOk()  { bip(120); }
void bipLoi() { bip(600); digitalWrite(PIN_LED_DO, HIGH); hetLedDo = millis() + 1000; }

void xuLyHetGio() {
  uint32_t now = millis();
  if (cuaDangMo && (int32_t)(now - hanDongCua) >= 0) { cuaDangMo = false; capNhatRelay(); }
  if (hetBip && (int32_t)(now - hetBip) >= 0) {
#if BUZZER_PASSIVE
    noTone(PIN_BUZZER);
#else
    digitalWrite(PIN_BUZZER, LOW);
#endif
    hetBip = 0;
  }
  if (hetLedDo && (int32_t)(now - hetLedDo) >= 0) { digitalWrite(PIN_LED_DO, LOW); hetLedDo = 0; }
}

// ============================================================================
//  OLED (hien thi khong dau vi font mac dinh khong co dau tieng Viet)
// ============================================================================
void thongBao(const String &d1, const String &d2) {
  tb1 = d1; tb2 = d2;
  hanThongBao = millis() + THOI_GIAN_THONG_BAO_MS;
  lanVeCuoi = 0;   // ve lai ngay
  Serial.printf("[OLED] %s | %s\n", d1.c_str(), d2.c_str());
}

void veManHinh() {
  if (!oledOk) return;
  oled.clearDisplay();
  oled.setTextColor(OLED_TRANG);
  oled.setTextSize(1);

  // Dong tieu de: ten + trang thai mang + gio
  oled.setCursor(0, 0);
  oled.print("THU VIEN");
  struct tm t;
  if (getLocalTime(&t, 0)) { oled.setCursor(56, 0); oled.printf("%02d:%02d", t.tm_hour, t.tm_min); }
  oled.setCursor(92, 0);
  oled.print(iot.wifiOk() ? "W" : "-");
  oled.print(iot.mqttOk() ? "C" : "-");
  oled.print(giuCuaMo ? "M" : " ");
  oled.print(choPhepDoiMa ? "D" : " ");
  oled.drawLine(0, 10, 127, 10, OLED_TRANG);

  if (hanThongBao && (int32_t)(millis() - hanThongBao) < 0) {
    oled.setTextSize(2);
    oled.setCursor(0, 18);
    oled.println(tb1);
    oled.setTextSize(1);
    oled.setCursor(0, tb1.length() > 10 ? 54 : 44);   // dong 1 dai thi xuong 2 hang
    oled.println(tb2);
  } else if (cheDo == NHAP_MA) {
    oled.setCursor(0, 16); oled.print("NHAP MAT KHAU");
    oled.setTextSize(2); oled.setCursor(16, 30);
    for (int i = 0; i < 4; i++) oled.print(i < (int)maNhap.length() ? "* " : "_ ");
    oled.setTextSize(1); oled.setCursor(0, 54); oled.print("#:xac nhan  *:xoa");
  } else if (cheDo == DOI_MA) {
    oled.setCursor(0, 16); oled.print("NHAP MA MOI (4 so)");
    oled.setTextSize(2); oled.setCursor(16, 30);
    for (int i = 0; i < 4; i++) {
      if (i < (int)maNhap.length()) { oled.print(maNhap[i]); oled.print(' '); }
      else oled.print("_ ");
    }
    oled.setTextSize(1); oled.setCursor(0, 54); oled.print("Du 4 so tu luu  *:huy");
  } else if (cheDo == NAP_THE) {
    int conLai = max(0, (int)((int32_t)(hanNapThe - millis()) / 1000) + 1);
    oled.setTextSize(2); oled.setCursor(0, 16); oled.print("MOI VAO");
    oled.setTextSize(1); oled.setCursor(0, 36); oled.print("Quet the moi de nap");
    oled.setCursor(0, 46); oled.printf("Con %d s", conLai);
    oled.setCursor(0, 56); oled.print("*: dong");
  } else {
    oled.setCursor(0, 16); oled.print("Dang trong TV:");
    oled.setTextSize(2); oled.setCursor(90, 14); oled.print(kho.soNguoiTrong());
    oled.setTextSize(1);
    oled.setCursor(0, 34); oled.printf("Vao: %lu  Ra: %lu", (unsigned long)kho.soLieu().luotVao, (unsigned long)kho.soLieu().luotRa);
    oled.setCursor(0, 54);
    if (!rc522Ok) oled.print("LOI DAU DOC THE!");
    else if (khoaPhim) oled.printf("KHOA PHIM: con %d s", max(0, (int)((int32_t)(hanKhoaPhim - millis()) / 1000) + 1));
    else oled.print("Quet the / nhap ma");
  }
  oled.display();
}

// ============================================================================
//  Gui du lieu len CoreIoT
// ============================================================================
// F9: mo ta the dang chon, vd "2/5 4A:3F:B2:1C (dang dung)"
String moTaTheChon() {
  if (viTriChon < 0 || viTriChon >= kho.soThe()) return "chua chon";
  const TheBanDoc &t = kho.the(viTriChon);
  return String(viTriChon + 1) + "/" + String(kho.soThe()) + " " + CardStore::uidThanhChuoi(t.uid, t.len) +
         (t.hoatDong ? " (dang dung)" : " (bi khoa)");
}

String trangThaiJson() {
  SoLieuNgay &s = kho.soLieu();
  String j = "{";
  j += "\"so_nguoi_hien_tai\":" + String(kho.soNguoiTrong());
  j += ",\"luot_vao_hom_nay\":" + String(s.luotVao);
  j += ",\"luot_ra_hom_nay\":" + String(s.luotRa);
  j += ",\"cua_mo\":" + String((cuaDangMo || giuCuaMo) ? "true" : "false");
  j += ",\"giu_cua_mo\":" + String(giuCuaMo ? "true" : "false");
  j += ",\"cho_phep_doi_ma\":" + String(choPhepDoiMa ? "true" : "false");
  j += ",\"khoa_phim\":" + String(khoaPhim ? "true" : "false");
  j += ",\"the_dang_chon\":\"" + moTaTheChon() + "\"";
  j += ",\"so_the\":" + String(kho.soThe());
  j += ",\"dau_doc_ok\":" + String(rc522Ok ? "true" : "false");
  return j + "}";
}

void guiTrangThai() { iot.guiTelemetry(trangThaiJson()); }

void guiDanhSachThe() {
  iot.guiThuocTinh("{\"so_the\":" + String(kho.soThe()) + ",\"danh_sach_the\":" + kho.danhSachJson() + "}");
}

// suKien: VAO, RA, TU_CHOI, NAP_THE, MAT_KHAU, DOI_MA,
//         KHOA_PHIM, MO_PHIM, KHOA_THE, MO_THE, XOA_THE, RPC, RESET_NGAY
void ghiSuKien(const char *suKien, const String &uid, const char *ketQua) {
  Serial.printf("[SU KIEN] %s uid=%s ket_qua=%s | trong=%d\n", suKien, uid.c_str(), ketQua, kho.soNguoiTrong());
  String j = trangThaiJson();
  j.remove(j.length() - 1);   // bo dau '}' de noi them truong
  j += ",\"su_kien\":\"" + String(suKien) + "\",\"uid\":\"" + uid + "\",\"ket_qua\":\"" + ketQua + "\"}";
  iot.guiTelemetry(j);
}

// ============================================================================
//  Quet the (F1, F5, nap the cua F2)
// ============================================================================
void tuChoi(const char *lyDo, const String &uid, const char *ketQua) {
  thongBao(lyDo, uid);
  bipLoi();
  ghiSuKien("TU_CHOI", uid, ketQua);
}

void xuLyThe(const uint8_t *uid, uint8_t len) {
  // Chong quet dup: cung 1 the trong chongDupMs thi bo qua.
  // Trong cua so nap the thi luon xu ly, ke ca the vua quet xong (cua so dong ngay sau 1 the).
  bool dangNap = (cheDo == NAP_THE);
  if (!dangNap && len == lenCuoi && memcmp(uid, uidCuoi, len) == 0 && millis() - lucQuetCuoi < chongDupMs) return;
  memcpy(uidCuoi, uid, len); lenCuoi = len; lucQuetCuoi = millis();
  chongDupMs = dangNap ? CHONG_DUP_SAU_NAP_MS : CHONG_QUET_DUP_MS;

  String uidS = CardStore::uidThanhChuoi(uid, len);
  int idx = kho.timThe(uid, len);

  if (dangNap) {
    cheDo = CHO;
    if (idx >= 0) {
      thongBao("THE DA CO", uidS); bipLoi();
      ghiSuKien("NAP_THE", uidS, "da_ton_tai");
    } else if (kho.themThe(uid, len)) {
      thongBao("DA NAP THE", uidS); bipOk();
      ghiSuKien("NAP_THE", uidS, "thanh_cong");
      guiDanhSachThe();
    } else {
      thongBao("BO NHO DAY", uidS); bipLoi();
      ghiSuKien("NAP_THE", uidS, "bo_nho_day");
    }
    return;
  }

  cheDo = CHO; maNhap = "";   // dang nhap ma ma quet the thi huy nhap ma
  if (idx < 0)                 { tuChoi("THE LA", uidS, "the_la"); return; }
  if (!kho.the(idx).hoatDong)  { tuChoi("THE BI KHOA", uidS, "the_bi_khoa"); return; }

  SoLieuNgay &s = kho.soLieu();
  if (!kho.the(idx).trongThuVien) {
    kho.datTrongThuVien(idx, true);
    s.luotVao++;
    kho.luuSoLieu();
    moCua(); bipOk();
    thongBao("MOI VAO", uidS);
    ghiSuKien("VAO", uidS, "cho_phep");
  } else {
    kho.datTrongThuVien(idx, false);
    s.luotRa++;
    kho.luuSoLieu();
    moCua(); bipOk();
    thongBao("TAM BIET", uidS);
    ghiSuKien("RA", uidS, "cho_phep");
  }
}

// ============================================================================
//  Keypad (F2)
// ============================================================================
// Het cua so nap the (bam * hoac het 10 s): ve man hinh cho, khong thong ke khach
void dongCuaSoNapThe() {
  cheDo = CHO;
  lanVeCuoi = 0;
}

// F13: khoa keypad; the van quet duoc binh thuong
void khoaKeypad() {
  khoaPhim = true;
  hanKhoaPhim = millis() + THOI_GIAN_KHOA_PHIM_MS;
  thongBao("KHOA PHIM", "Sai ma qua nhieu lan");
  ghiSuKien("KHOA_PHIM", "", "sai_nhieu_lan");
}

void moKeypad(const char *lyDo) {
  soLanSai = 0;
  if (!khoaPhim) return;
  khoaPhim = false;
  thongBao("MO PHIM", "Keypad dung lai duoc");
  ghiSuKien("MO_PHIM", "", lyDo);
}

void xuLyPhim(char k) {
  if (khoaPhim) { lanVeCuoi = 0; return; }   // man hinh cho dang dem nguoc
  lanBamCuoi = millis();
  bool laSo = (k >= '0' && k <= '9');
  switch (cheDo) {
    case CHO:
      if (laSo) { cheDo = NHAP_MA; maNhap = String(k); bip(30); }
      break;
    case NHAP_MA:
      if (laSo) {
        if (maNhap.length() < 4) maNhap += k;
        bip(30);
        // Dang cho phep doi ma tu dashboard + bam 0000 -> vao che do doi ma
        if (choPhepDoiMa && maNhap == MA_VAO_DOI_MA) {
          cheDo = DOI_MA; maNhap = ""; bipOk();
          thongBao("DOI MA", "Nhap 4 so ma moi");
          hanThongBao = millis() + 800;
        }
      } else if (k == '*') {
        if (maNhap.length() == 0) cheDo = CHO;
        maNhap = "";
      } else if (k == '#') {
        bool dung = (maNhap == kho.matKhau());
        maNhap = "";
        if (dung) {
          soLanSai = 0;
          moCua(); bipOk();
          cheDo = NAP_THE;
          hanNapThe = millis() + THOI_GIAN_NAP_THE_MS;
          ghiSuKien("MAT_KHAU", "", "dung");
        } else {
          cheDo = CHO;
          soLanSai++;
          tuChoi("SAI MA", "Con " + String(SO_LAN_SAI_TOI_DA - soLanSai) + " lan thu", "sai_mat_khau");
          if (soLanSai >= SO_LAN_SAI_TOI_DA) khoaKeypad();
        }
      }
      break;
    case NAP_THE:
      if (k == '*') dongCuaSoNapThe();
      break;
    case DOI_MA:
      if (laSo) {
        maNhap += k; bip(30);
        if (maNhap.length() == 4) {
          String moi = maNhap; maNhap = ""; cheDo = CHO;
          if (moi == MA_VAO_DOI_MA) {
            tuChoi("MA KHONG HOP LE", "Khong dung " MA_VAO_DOI_MA, "doi_ma_khong_hop_le");
          } else if (kho.doiMatKhau(moi)) {
            thongBao("DA DOI MA", "Mat khau moi da luu"); bipOk();
            ghiSuKien("DOI_MA", "", "thanh_cong");   // khong gui mat khau len mang
          } else {
            tuChoi("LOI LUU MA", "", "doi_ma_loi");
          }
        }
      } else if (k == '*') {
        cheDo = CHO; maNhap = "";
        thongBao("HUY DOI MA", "Ma cu giu nguyen");
        ghiSuKien("DOI_MA", "", "huy");
      }
      break;
  }
  lanVeCuoi = 0;
}

// ============================================================================
//  Lenh tu dashboard CoreIoT (RPC)
// ============================================================================
static bool layBool(cJSON *p) {
  if (!p) return false;
  if (cJSON_IsBool(p)) return cJSON_IsTrue(p);
  if (cJSON_IsNumber(p)) return p->valuedouble != 0;
  if (cJSON_IsString(p)) return strcmp(p->valuestring, "true") == 0 || strcmp(p->valuestring, "1") == 0;
  if (cJSON_IsObject(p)) {
    cJSON *v = cJSON_GetObjectItem(p, "value");
    if (!v) v = cJSON_GetObjectItem(p, "state");
    return layBool(v);
  }
  return false;
}

static String layChuoi(cJSON *p, const char *khoa) {
  if (!p) return "";
  if (cJSON_IsObject(p)) p = cJSON_GetObjectItem(p, khoa);
  if (cJSON_IsString(p)) return String(p->valuestring);
  if (cJSON_IsNumber(p)) { char b[12]; snprintf(b, sizeof(b), "%04d", (int)p->valuedouble); return String(b); }
  return "";
}

void xuLyLenh(const LenhRpc &l) {
  Serial.printf("[RPC] %s %s\n", l.method, l.params);
  cJSON *p = cJSON_Parse(l.params);
  String m = l.method;
  String traLoi = "{\"ok\":true}";
  bool doiThe = false;
  String suKien = "RPC", uidSk, ketQua = l.method;

  if (m == "setValue" || m == "setRelay") {           // F3a: cong tac giu cua mo / khoa
    giuCuaMo = layBool(p);
    capNhatRelay();
    traLoi = giuCuaMo ? "true" : "false";
    thongBao(giuCuaMo ? "MO TU XA" : "KHOA TU XA", "Lenh tu dashboard");
  } else if (m == "getValue" || m == "getRelay") {
    traLoi = giuCuaMo ? "true" : "false";
  } else if (m == "setDoiMa") {                        // cong tac cho phep doi ma bang keypad
    choPhepDoiMa = layBool(p);
    if (!choPhepDoiMa && cheDo == DOI_MA) { cheDo = CHO; maNhap = ""; }
    traLoi = choPhepDoiMa ? "true" : "false";
    thongBao(choPhepDoiMa ? "CHO DOI MA" : "KHOA DOI MA", choPhepDoiMa ? "Bam " MA_VAO_DOI_MA " de doi" : "Lenh tu dashboard");
  } else if (m == "getDoiMa") {
    traLoi = choPhepDoiMa ? "true" : "false";
  } else if (m == "openDoor") {                        // mo 1 lan (THOI_GIAN_MO_CUA_MS)
    moCua(); bipOk();
    thongBao("MO TU XA", "Lenh tu dashboard");
  } else if (m == "setPassword") {                     // F3b: doi mat khau keypad
    String moi = layChuoi(p, "password");
    if (moi.length() == 0) moi = layChuoi(p, "mat_khau");
    bool ok = (moi != MA_VAO_DOI_MA) && kho.doiMatKhau(moi);
    traLoi = ok ? "{\"ok\":true}" : "{\"ok\":false,\"loi\":\"can dung 4 chu so\"}";
    if (ok) thongBao("DOI MA", "Mat khau da doi");
  } else if (m == "resetCount") {                      // F12: dua so nguoi ve 0
    kho.tatCaRaNgoai();
    kho.resetSoLieu(kho.soLieu().ngay);
    thongBao("RESET", "So nguoi = 0");
    doiThe = true;
  } else if (m == "blockCard" || m == "deleteCard") {  // F9
    String uid = layChuoi(p, "uid");
    int idx = kho.timThe(uid);
    if (idx >= 0) uidSk = uid;
    if (idx < 0) {
      traLoi = "{\"ok\":false,\"loi\":\"khong tim thay the\"}";
    } else if (m == "deleteCard") {
      kho.xoaThe(idx); doiThe = true;
      viTriChon = -1;   // thu tu the da doi, bat chon lai de khong khoa nham
      suKien = "XOA_THE"; ketQua = "thanh_cong";
    } else {
      cJSON *b = cJSON_IsObject(p) ? cJSON_GetObjectItem(p, "block") : nullptr;
      bool khoa = b ? layBool(b) : true;
      kho.datHoatDong(idx, !khoa);
      doiThe = true;
      suKien = khoa ? "KHOA_THE" : "MO_THE"; ketQua = "thanh_cong";
    }
  } else if (m == "theTiep" || m == "theTruoc") {      // F9: chuyen the dang chon
    int n = kho.soThe();
    if (n == 0) viTriChon = -1;
    else if (viTriChon < 0) viTriChon = (m == "theTiep") ? 0 : n - 1;
    else viTriChon = (viTriChon + (m == "theTiep" ? 1 : n - 1)) % n;
    traLoi = "\"" + moTaTheChon() + "\"";
    suKien = "";        // chi xem, khong ghi vao lich su
  } else if (m == "khoaTheChon" || m == "moTheChon" || m == "xoaTheChon") {   // F9
    suKien = (m == "khoaTheChon") ? "KHOA_THE" : (m == "moTheChon") ? "MO_THE" : "XOA_THE";
    if (viTriChon < 0 || viTriChon >= kho.soThe()) {
      ketQua = "chua_chon_the";
    } else {
      const TheBanDoc &t = kho.the(viTriChon);
      uidSk = CardStore::uidThanhChuoi(t.uid, t.len);
      ketQua = "thanh_cong";
      if (m == "khoaTheChon")     kho.datHoatDong(viTriChon, false);
      else if (m == "moTheChon")  kho.datHoatDong(viTriChon, true);
      else if (t.hoatDong)        ketQua = "phai_khoa_truoc";   // tranh bam nham la mat the
      else { kho.xoaThe(viTriChon); viTriChon = -1; }
    }
    doiThe = (ketQua == "thanh_cong");
    traLoi = String("{\"ok\":") + (doiThe ? "true" : "false") + ",\"ket_qua\":\"" + ketQua + "\"}";
    if (doiThe) thongBao(m == "khoaTheChon" ? "KHOA THE" : m == "moTheChon" ? "MO THE" : "XOA THE", uidSk);
  } else if (m == "unlockKeypad") {                    // F13: mo khoa keypad som
    moKeypad("tu_dashboard");
    suKien = "";        // moKeypad da tu ghi su kien
  } else if (m == "getState") {
    traLoi = trangThaiJson();
  } else {
    traLoi = "{\"ok\":false,\"loi\":\"lenh khong ho tro\"}";
  }

  if (p) cJSON_Delete(p);
  iot.traLoi(l.id, traLoi);
  if (suKien.length()) ghiSuKien(suKien.c_str(), uidSk, ketQua.c_str());
  else guiTrangThai();
  if (doiThe) guiDanhSachThe();
}

// ============================================================================
//  Reset cuoi ngay (F12)
// ============================================================================
void kiemTraNgayMoi() {
  struct tm t;
  if (!getLocalTime(&t, 0)) return;   // chua co gio tu Internet
  uint32_t homNay = (t.tm_year + 1900) * 10000UL + (t.tm_mon + 1) * 100UL + t.tm_mday;
  SoLieuNgay &s = kho.soLieu();
  if (s.ngay == 0) { s.ngay = homNay; kho.luuSoLieu(); return; }
  if (s.ngay != homNay) {
    kho.tatCaRaNgoai();
    kho.resetSoLieu(homNay);
    ghiSuKien("RESET_NGAY", "", "ngay_moi");
    guiDanhSachThe();
  }
}

// ============================================================================
//  RC522
// ============================================================================
bool khoiDongRc522() {
  rfid.PCD_Init();
  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.printf("[RC522] phien ban chip 0x%02X -> %s\n", v, (v == 0x00 || v == 0xFF) ? "LOI" : "OK");
  return !(v == 0x00 || v == 0xFF);
}

// Dau doc co the tu reset (nhieu khi relay dong/ngat, sut nguon): chip van tra loi
// nhung anten da tat nen khong doc duoc the. Kiem tra ca hai.
bool rc522ConTot() {
  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  if (v == 0x00 || v == 0xFF) return false;
  return (rfid.PCD_ReadRegister(MFRC522::TxControlReg) & 0x03) == 0x03;   // 2 bit bat anten
}

// ============================================================================
void setup() {
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? HIGH : LOW);   // relay tat truoc khi bat OUTPUT
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_XANH, OUTPUT);
  pinMode(PIN_LED_DO, OUTPUT);
  capNhatRelay();

  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== KIEM SOAT RA VAO THU VIEN ===");

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  oledOk = OLED_BEGIN();
  Serial.printf("[OLED] %s\n", oledOk ? "OK" : "LOI");

  SPI.begin(PIN_RC_SCK, PIN_RC_MISO, PIN_RC_MOSI, PIN_RC_SS);
  rc522Ok = khoiDongRc522();

  kho.begin();
  Serial.printf("[KHO] %d the, %d nguoi dang trong\n", kho.soThe(), kho.soNguoiTrong());

  coWifi = strcmp(WIFI_SSID, "TEN_WIFI_CUA_BAN") != 0;
  if (coWifi) {
    iot.begin(WIFI_SSID, WIFI_PASS, COREIOT_HOST, COREIOT_PORT, COREIOT_TOKEN);
    configTzTime(MUI_GIO, "pool.ntp.org", "time.google.com");
    Serial.println("[WIFI] dang ket noi...");
  } else {
    Serial.println("[WIFI] chua dien secrets.h -> chay offline");
  }
  thongBao("SAN SANG", rc522Ok ? "" : "Kiem tra RC522");
}

void loop() {
  uint32_t now = millis();

  // --- Mang ---
  if (coWifi) {
    iot.loop();
    LenhRpc l;
    while (iot.layLenh(l)) xuLyLenh(l);
    bool mqttNay = iot.mqttOk();
    if (mqttNay && !mqttTruoc) { guiTrangThai(); guiDanhSachThe(); Serial.println("[COREIOT] da ket noi"); }
    mqttTruoc = mqttNay;
    if (now - lanGuiCuoi > CHU_KY_GUI_TRANG_THAI_MS) { lanGuiCuoi = now; guiTrangThai(); }
    if (now - lanKiemNgay > 10000) { lanKiemNgay = now; kiemTraNgayMoi(); }
  }

  // --- Keypad ---
  char k = keypad.getKey();
  if (k) xuLyPhim(k);

  // --- The ---
  if (rc522Ok) {
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
      xuLyThe(rfid.uid.uidByte, rfid.uid.size);
      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
    if (now - lanThuRc522 > 2000) {   // kiem tra dau doc moi 2 s, hong thi khoi dong lai ngay
      lanThuRc522 = now;
      if (!rc522ConTot()) {
        Serial.println("[RC522] dau doc bi reset/mat ket noi -> khoi dong lai");
        rc522Ok = khoiDongRc522();
      }
    }
  } else if (now - lanThuRc522 > 5000) {   // dau doc loi -> thu lai moi 5 s
    lanThuRc522 = now;
    rc522Ok = khoiDongRc522();
    if (rc522Ok) thongBao("DAU DOC OK", "");
  }

  // --- Het gio ---
  // Dung millis() moi + so sanh co dau: lanBamCuoi co the moi hon 'now' (phim vua bam trong vong loop nay)
  int32_t tuLanBam = (int32_t)(millis() - lanBamCuoi);
  if (cheDo == NHAP_MA && tuLanBam > HET_HAN_NHAP_MA_MS) { cheDo = CHO; maNhap = ""; lanVeCuoi = 0; }
  if (cheDo == NAP_THE && (int32_t)(now - hanNapThe) >= 0) dongCuaSoNapThe();
  if (cheDo == DOI_MA && tuLanBam > HET_HAN_DOI_MA_MS) {
    cheDo = CHO; maNhap = ""; thongBao("HET GIO", "Ma cu giu nguyen");
  }
  if (khoaPhim && (int32_t)(now - hanKhoaPhim) >= 0) moKeypad("het_gio");
  xuLyHetGio();

  // --- Man hinh: ve lai moi 500 ms hoac khi co thay doi ---
  if (lanVeCuoi == 0 || now - lanVeCuoi > 500) { lanVeCuoi = now; veManHinh(); }
}
