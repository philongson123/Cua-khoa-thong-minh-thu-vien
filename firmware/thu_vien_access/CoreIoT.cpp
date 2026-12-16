#include "CoreIoT.h"
#include <WiFi.h>
#include "mqtt_client.h"
#include "cJSON.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

static const char *TOPIC_TELEMETRY = "v1/devices/me/telemetry";
static const char *TOPIC_ATTR      = "v1/devices/me/attributes";
static const char *TOPIC_RPC_SUB   = "v1/devices/me/rpc/request/+";
static const char *TIEN_TO_RPC     = "v1/devices/me/rpc/request/";

static void boXuLySuKien(void *arg, esp_event_base_t, int32_t eventId, void *eventData) {
  static_cast<CoreIoT *>(arg)->_onEvent(eventId, eventData);
}

void CoreIoT::begin(const char *ssid, const char *pass, const char *host, int port, const char *token) {
  _ssid = ssid; _pass = pass; _host = host; _port = port; _token = token;
  _hangDoi = xQueueCreate(8, sizeof(LenhRpc));
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(_ssid.c_str(), _pass.c_str());
  _lanThuWifi = millis();
}

bool CoreIoT::wifiOk() const { return WiFi.status() == WL_CONNECTED; }

void CoreIoT::loop() {
  if (!wifiOk()) {
    // thu ket noi lai moi 15 s, khong chan chuong trinh chinh
    if (millis() - _lanThuWifi > 15000) {
      _lanThuWifi = millis();
      WiFi.disconnect();
      WiFi.begin(_ssid.c_str(), _pass.c_str());
    }
    return;
  }
  if (!_mqttDaChay) {
    esp_mqtt_client_config_t cfg = {};
    cfg.broker.address.hostname = _host.c_str();
    cfg.broker.address.port = _port;
    cfg.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
    cfg.credentials.username = _token.c_str();   // ThingsBoard: token lam username
    cfg.session.keepalive = 30;
    esp_mqtt_client_handle_t c = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(c, MQTT_EVENT_ANY, boXuLySuKien, this);
    esp_mqtt_client_start(c);   // esp-mqtt tu ket noi lai khi rot mang
    _client = c;
    _mqttDaChay = true;
  }
}

void CoreIoT::_onEvent(int32_t eventId, void *eventData) {
  esp_mqtt_event_handle_t e = (esp_mqtt_event_handle_t)eventData;
  switch ((esp_mqtt_event_id_t)eventId) {
    case MQTT_EVENT_CONNECTED:
      _mqttOk = true;
      esp_mqtt_client_subscribe_single((esp_mqtt_client_handle_t)_client, TOPIC_RPC_SUB, 1);
      break;
    case MQTT_EVENT_DISCONNECTED:
      _mqttOk = false;
      break;
    case MQTT_EVENT_DATA: {
      // Chi xu ly goi tin tron ven, nho
      if (e->current_data_offset != 0 || e->data_len != e->total_data_len || e->data_len > 400) break;
      String topic(e->topic, e->topic_len);
      if (!topic.startsWith(TIEN_TO_RPC)) break;
      LenhRpc l = {};
      strlcpy(l.id, topic.substring(strlen(TIEN_TO_RPC)).c_str(), sizeof(l.id));
      String data(e->data, e->data_len);
      cJSON *root = cJSON_Parse(data.c_str());
      if (!root) break;
      cJSON *m = cJSON_GetObjectItem(root, "method");
      if (cJSON_IsString(m)) strlcpy(l.method, m->valuestring, sizeof(l.method));
      cJSON *p = cJSON_GetObjectItem(root, "params");
      if (p) {
        char *ps = cJSON_PrintUnformatted(p);
        if (ps) { strlcpy(l.params, ps, sizeof(l.params)); cJSON_free(ps); }
      }
      cJSON_Delete(root);
      xQueueSend((QueueHandle_t)_hangDoi, &l, 0);
      break;
    }
    default:
      break;
  }
}

bool CoreIoT::guiTelemetry(const String &json) {
  if (!_mqttOk) return false;
  return esp_mqtt_client_publish((esp_mqtt_client_handle_t)_client, TOPIC_TELEMETRY, json.c_str(), 0, 0, 0) >= 0;
}

bool CoreIoT::guiThuocTinh(const String &json) {
  if (!_mqttOk) return false;
  return esp_mqtt_client_publish((esp_mqtt_client_handle_t)_client, TOPIC_ATTR, json.c_str(), 0, 0, 0) >= 0;
}

bool CoreIoT::layLenh(LenhRpc &lenh) {
  if (!_hangDoi) return false;
  return xQueueReceive((QueueHandle_t)_hangDoi, &lenh, 0) == pdTRUE;
}

void CoreIoT::traLoi(const char *id, const String &json) {
  if (!_mqttOk) return;
  String topic = String("v1/devices/me/rpc/response/") + id;
  esp_mqtt_client_publish((esp_mqtt_client_handle_t)_client, topic.c_str(), json.c_str(), 0, 0, 0);
}
