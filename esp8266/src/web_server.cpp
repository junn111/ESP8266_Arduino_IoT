// 웹 서버 및 HTTP API 관리
#include "system.h"
#include "device.h"
#include "wifi.h"

#include <LittleFS.h>
#include <ArduinoJson.h>

#include <ESPAsyncTCP.h> // ESP8266 비동기 TCP 통신
#include <ESPAsyncWebServer.h> // 비동기 웹 서버

// 웹 서버 설정
AsyncWebServer server(80);

// WebSocket 설정
AsyncWebSocket ws("/ws");

// 메인 웹페이지 제공
void handleRoot(AsyncWebServerRequest *request) {

   // 메인 웹페이지 파일 존재 여부 확인
  if (!LittleFS.exists("/index.html")) {
    request->send(404, "text/plain; charset=utf-8", "메인 웹페이지를 찾을 수 없습니다.");
    return;
  }

   // 메인 웹페이지 제공
  request->send(LittleFS, "/index.html", "text/html; charset=utf-8");
}

// JavaScript 파일 제공
void handleScript(AsyncWebServerRequest *request) {

  if (!LittleFS.exists("/script.js")) {
    request->send(404, "text/plain; charset=utf-8", "JavaScript 파일을 찾을 수 없습니다.");
    return;
  }

  request->send(LittleFS, "/script.js", "application/javascript; charset=utf-8");
}

// 온습도, LED 밝기 데이터 JSON 형식으로 전송
void handleTemperature(AsyncWebServerRequest *request) {
  String json = "{\"temperature\":" + String(getTemperature()) +
                ",\"humidity\":" + String(getHumidity()) +
                ",\"ledValue\":" + String(getLedValue()) + "}";

  request->send(200, "application/json", json);
}

// 웹페이지 실시간 데이터 수신 연결 설정
void handleEvents(
  AsyncWebSocket *server, // 이벤트가 발생한 WebSocket 객체의 주소
  AsyncWebSocketClient *client, // 이벤트를 발생시킨 클라이언트 객체의 주소
  AwsEventType type, // 발생한 이벤트의 종류
  void *arg, 	// 이벤트에 관한 추가 정보의 주소
  uint8_t *data, 	// 수신한 데이터의 시작 주소
  size_t len // 이번에 전달된 데이터의 길이
  ) {

  if (type == WS_EVT_CONNECT) {
    Serial.printf("웹페이지 실시간 데이터 수신 연결됨: 클라이언트 ID %u\n", client->id());
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("웹페이지 실시간 데이터 수신 연결 해제: 클라이언트 ID %u\n", client->id());
  }

  // 웹페이지에서 전송한 데이터 처리
  if (type == WS_EVT_DATA) {
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
      String message = String((char *)data, len);
      Serial.printf("웹페이지에서 전송한 데이터 수신: 클라이언트 ID %u, 데이터: %s\n", client->id(), message.c_str());
    }
  }
}

// CSS 파일 제공
void handleStyle(AsyncWebServerRequest *request) {

  if (!LittleFS.exists("/style.css")) {
    request->send(404, "text/plain; charset=utf-8", "CSS 파일을 찾을 수 없습니다.");
    return;
  }

  request->send(LittleFS, "/style.css", "text/css; charset=utf-8");
}

// LED 밝기 제어
void handleLED() {

  // LED 밝기 값이 없는 경우
  if (!server.hasArg("value")) {
    server.send(400, "application/json; charset=utf-8",
                "{\"success\":false,\"message\":\"value 파라미터 없음\"}");
    return;
  }

  int brightness = server.arg("value").toInt();

  // Arduino로 LED 밝기 제어 명령 전송
  setLedBrightness(brightness);

  // LED 제어 명령 접수 응답
  server.send(202, "application/json; charset=utf-8",
              "{\"pending\":true,\"message\":\"LED 제어 명령 전송 완료\"}");
}

// Wi-Fi 연결 상태 확인 및 JSON 형식으로 응답 전송
void handleWiFiStatus() {

  String wifiStatus = "연결 되지 않음";
  String ipAddress = "N/A";
  String WiFiSSID = "N/A";

  if (isWiFiConnected()) {
    wifiStatus = "연결됨";
    ipAddress = WiFi.localIP().toString();
    WiFiSSID = WiFi.SSID();
  }

  String json = "{";
  json += "\"status\": \"" + wifiStatus + "\",";
  json += "\"ip\": \"" + ipAddress + "\",";
  json += "\"ssid\": \"" + WiFiSSID + "\"";
  json += "}";

  server.send(200, "application/json; charset=utf-8", json);
}

// 웹페이지에서 전송한 SSID 및 비밀번호 수신 및 처리
void handleWiFiSettings() {

  String json = server.arg("plain");
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, json);

  if (error) {
    server.send(400, "application/json; charset=utf-8",
                "{\"message\":\"잘못된 JSON 형식입니다.\"}");
    return;
  }

  if (doc["ssid"].as<String>().isEmpty()) {
    server.send(400, "application/json; charset=utf-8",
                "{\"message\":\"SSID가 비어 있습니다.\"}");
    return;
  }

  // Wi-Fi 연결 정보 변경
  setWiFiSettings(doc["ssid"].as<String>(),
                  doc["password"].as<String>());

  server.send(200, "application/json; charset=utf-8",
              "{\"message\":\"Wi-Fi 설정 정보가 접수되었습니다.\"}");
}

// 웹 서버 초기화
void webInit() {

  LittleFS.begin();

  // 웹페이지 주소 설정
  server.on("/", handleRoot); // 메인 웹페이지 제공
  server.on("/script.js", handleScript); // JavaScript 파일 제공
  server.on("/style.css", handleStyle); // CSS 파일 제공
  server.on("/temperature", handleTemperature); // 온습도, LED 밝기 데이터 JSON 형식으로 전송
  server.on("/events", handleEvents); // 실시간 데이터 전송 주소 등록
  server.on("/led", handleLED); // LED 밝기 제어 주소 등록

  server.on("/wifi", handleRoot); // Wi-Fi 설정 페이지 제공
  server.on("/wifi_status", handleWiFiStatus); // Wi-Fi 연결 상태 확인 및 JSON 형식으로 응답 전송
  server.on("/api/wifi", HTTP_POST, handleWiFiSettings); // Wi-Fi 설정 정보 수신 및 처리

  // 웹 서버 시작
  server.begin();
  Serial.println("웹 서버 시작");
}

// 웹 서버 요청 처리
void webUpdate() {
  server.handleClient();
}
