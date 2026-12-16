// CardStore.h - luu danh sach the, mat khau va so lieu trong ngay vao bo nho flash (NVS)
// Tach rieng lop nay de giai doan cuoi chi can thay nguon du lieu (DB rieng)
// ma khong phai sua logic quet the.
#pragma once
#include <Arduino.h>
#include <Preferences.h>
#include "config.h"

struct TheBanDoc {
  uint8_t uid[10];
  uint8_t len;
  uint8_t trongThuVien;  // 1 = dang o trong, 0 = o ngoai
  uint8_t hoatDong;      // 1 = dung duoc, 0 = bi khoa
};

struct SoLieuNgay {
  uint32_t ngay;          // yyyymmdd, 0 = chua co gio
  uint32_t luotVao;
  uint32_t luotRa;
};

class CardStore {
 public:
  void begin();

  // ---- the ----
  int  timThe(const uint8_t *uid, uint8_t len) const;   // tra ve vi tri, -1 neu khong co
  int  timThe(const String &uidChuoi) const;
  bool themThe(const uint8_t *uid, uint8_t len);         // the moi: o ngoai, hoat dong
  bool xoaThe(int viTri);
  void datTrongThuVien(int viTri, bool trong);
  void datHoatDong(int viTri, bool hoatDong);
  const TheBanDoc &the(int viTri) const { return _the[viTri]; }
  int  soThe() const { return _soThe; }
  int  soNguoiTrong() const;
  void tatCaRaNgoai();
  String danhSachJson() const;                           // dung cho dashboard

  // ---- mat khau ----
  String matKhau() const { return _matKhau; }
  bool   doiMatKhau(const String &moi);                   // chi nhan dung 4 chu so

  // ---- so lieu trong ngay ----
  SoLieuNgay &soLieu() { return _soLieu; }
  void luuSoLieu();
  void resetSoLieu(uint32_t ngayMoi);

  static String uidThanhChuoi(const uint8_t *uid, uint8_t len);
  static bool   chuoiThanhUid(const String &s, uint8_t *uid, uint8_t &len);

 private:
  void luuThe();
  Preferences _pref;
  TheBanDoc _the[SO_THE_TOI_DA];
  int _soThe = 0;
  String _matKhau;
  SoLieuNgay _soLieu = {0, 0, 0};
};
