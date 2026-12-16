// CoreIoT.h - ket noi WiFi + MQTT toi CoreIoT (nen ThingsBoard)
// - Gui telemetry: v1/devices/me/telemetry
// - Gui thuoc tinh: v1/devices/me/attributes
// - Nhan lenh RPC: v1/devices/me/rpc/request/{id}, tra loi: v1/devices/me/rpc/response/{id}
// Dung thu vien MQTT co san trong goi ESP32 (esp-mqtt), khong can cai them.
#pragma once
#include <Arduino.h>

struct LenhRpc {
  char id[16];
  char method[32];
  char params[160];   // chuoi JSON cua truong "params"
};

class CoreIoT {
 public:
  void begin(const char *ssid, const char *pass, const char *host, int port, const char *token);
  void loop();                                  // goi trong loop(): giu WiFi, khoi dong MQTT
  bool wifiOk() const;
  bool mqttOk() const { return _mqttOk; }
  bool guiTelemetry(const String &json);
  bool guiThuocTinh(const String &json);
  bool layLenh(LenhRpc &lenh);                  // lay 1 lenh RPC dang cho (neu co)
  void traLoi(const char *id, const String &json);

  // dung noi bo boi bo xu ly su kien MQTT
  void _onEvent(int32_t eventId, void *eventData);

 private:
  void *_client = nullptr;
  void *_hangDoi = nullptr;
  volatile bool _mqttOk = false;
  bool _mqttDaChay = false;
  uint32_t _lanThuWifi = 0;
  String _ssid, _pass, _host, _token;
  int _port = 1883;
};
