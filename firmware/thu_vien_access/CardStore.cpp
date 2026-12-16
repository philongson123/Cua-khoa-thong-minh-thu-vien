#include "CardStore.h"

static const char *NS = "thuvien";

void CardStore::begin() {
  _pref.begin(NS, false);
  _soThe = _pref.getUInt("sothe", 0);
  if (_soThe > SO_THE_TOI_DA) _soThe = 0;
  if (_soThe > 0) {
    size_t n = _pref.getBytes("the", _the, sizeof(TheBanDoc) * _soThe);
    if (n != sizeof(TheBanDoc) * _soThe) _soThe = 0;  // du lieu hong -> bat dau lai
  }
  _matKhau = _pref.getString("matkhau", MAT_KHAU_MAC_DINH);
  _soLieu.ngay      = _pref.getUInt("ngay", 0);
  _soLieu.luotVao   = _pref.getUInt("vao", 0);
  _soLieu.luotRa    = _pref.getUInt("ra", 0);
  _pref.remove("khach");   // 14/12/2026: bo thong ke khach, xoa khoa cu
}

void CardStore::luuThe() {
  _pref.putUInt("sothe", _soThe);
  if (_soThe > 0) _pref.putBytes("the", _the, sizeof(TheBanDoc) * _soThe);
  else _pref.remove("the");
}

int CardStore::timThe(const uint8_t *uid, uint8_t len) const {
  for (int i = 0; i < _soThe; i++) {
    if (_the[i].len == len && memcmp(_the[i].uid, uid, len) == 0) return i;
  }
  return -1;
}

int CardStore::timThe(const String &uidChuoi) const {
  uint8_t uid[10], len;
  if (!chuoiThanhUid(uidChuoi, uid, len)) return -1;
  return timThe(uid, len);
}

bool CardStore::themThe(const uint8_t *uid, uint8_t len) {
  if (_soThe >= SO_THE_TOI_DA || len == 0 || len > 10) return false;
  if (timThe(uid, len) >= 0) return false;
  TheBanDoc &t = _the[_soThe++];
  memset(&t, 0, sizeof(t));
  memcpy(t.uid, uid, len);
  t.len = len;
  t.trongThuVien = 0;
  t.hoatDong = 1;
  luuThe();
  return true;
}

bool CardStore::xoaThe(int viTri) {
  if (viTri < 0 || viTri >= _soThe) return false;
  for (int i = viTri; i < _soThe - 1; i++) _the[i] = _the[i + 1];
  _soThe--;
  luuThe();
  return true;
}

void CardStore::datTrongThuVien(int viTri, bool trong) {
  if (viTri < 0 || viTri >= _soThe) return;
  _the[viTri].trongThuVien = trong ? 1 : 0;
  luuThe();
}

void CardStore::datHoatDong(int viTri, bool hoatDong) {
  if (viTri < 0 || viTri >= _soThe) return;
  _the[viTri].hoatDong = hoatDong ? 1 : 0;
  luuThe();
}

int CardStore::soNguoiTrong() const {
  int n = 0;
  for (int i = 0; i < _soThe; i++) n += _the[i].trongThuVien;
  return n;
}

void CardStore::tatCaRaNgoai() {
  for (int i = 0; i < _soThe; i++) _the[i].trongThuVien = 0;
  luuThe();
}

String CardStore::danhSachJson() const {
  String s = "[";
  for (int i = 0; i < _soThe; i++) {
    if (i) s += ",";
    s += "{\"uid\":\"" + uidThanhChuoi(_the[i].uid, _the[i].len) + "\"";
    s += ",\"trong\":" + String(_the[i].trongThuVien ? "true" : "false");
    s += ",\"hoat_dong\":" + String(_the[i].hoatDong ? "true" : "false") + "}";
  }
  return s + "]";
}

bool CardStore::doiMatKhau(const String &moi) {
  if (moi.length() != 4) return false;
  for (char c : moi) if (c < '0' || c > '9') return false;
  _matKhau = moi;
  _pref.putString("matkhau", _matKhau);
  return true;
}

void CardStore::luuSoLieu() {
  _pref.putUInt("ngay", _soLieu.ngay);
  _pref.putUInt("vao", _soLieu.luotVao);
  _pref.putUInt("ra", _soLieu.luotRa);
}

void CardStore::resetSoLieu(uint32_t ngayMoi) {
  _soLieu = {ngayMoi, 0, 0};
  luuSoLieu();
}

String CardStore::uidThanhChuoi(const uint8_t *uid, uint8_t len) {
  String s;
  for (uint8_t i = 0; i < len; i++) {
    if (uid[i] < 0x10) s += "0";
    s += String(uid[i], HEX);
    if (i < len - 1) s += ":";
  }
  s.toUpperCase();
  return s;
}

bool CardStore::chuoiThanhUid(const String &s, uint8_t *uid, uint8_t &len) {
  len = 0;
  String hex;
  for (char c : s) if (isxdigit((unsigned char)c)) hex += c;
  if (hex.length() == 0 || hex.length() % 2 != 0 || hex.length() > 20) return false;
  for (unsigned i = 0; i < hex.length(); i += 2) {
    uid[len++] = (uint8_t)strtoul(hex.substring(i, i + 2).c_str(), nullptr, 16);
  }
  return true;
}
