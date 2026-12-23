// 웹 서버 및 HTTP API 관리
#include "system.h"
#include "device.h"
#include "wifi.h"

#include <LittleFS.h>
#include <ArduinoJson.h>

#include <ESPAsyncTCP.h> // ESP8266 비동기 TCP 통신
#include <ESPAsyncWebServer.h> // 비동기 웹 서버
#include <AsyncJson.h> // 비동기 웹 서버의 JSON 요청 본문 수신 및 변환 처리

#include <set>

// 웹 서버 설정
AsyncWebServer server(80);

// WebSocket 설정
AsyncWebSocket ws("/ws");

// Wi-Fi 탐색 요청 클라이언트 ID 저장
std::set<uint32_t> clienid;

// 이전 Wi-Fi 탐색 결과 저장
String scanResult;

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
    // 스캔 중일 때, set 자료형 내부에 기록된 Client Id 인 경우에는 set에서 제거
    clienid.erase(client->id());
  }

  // 웹페이지에서 전송한 데이터 처리
  if (type == WS_EVT_DATA) {
    AwsFrameInfo *info = (AwsFrameInfo *)arg;

    // 완전한 단일 텍스트 프레임인지 확인
    // 웹페이지에서 전송한 데이터가 텍스트 형식이고, 마지막 프레임이며, 인덱스가 0이고, 길이가 len과 같고, opcode가 WS_TEXT인 경우
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {

      // 수신 데이터의 시작 주소부터 len 바이트만큼 문자열로 변환
      String message = "";

      // 각 데이터를 문자로 변환하고 문자열에 순서대로 추가
      for (size_t i = 0; i < len; i++) {
        message += (char)data[i];
      }

      // LED 밝기 제어 명령 처리
      if (message.startsWith("LED:")) {
        // "LED:" 이후의 밝기 값을 추출하고 정수로 변환
        int brightness = message.substring(4).toInt();
        // Arduino로 LED 밝기 제어 명령 전송
        setLedBrightness(brightness);
      }

      // Wi-Fi 탐색 요청 처리
      if (message == "WIFI_SCAN") {

        // 탐색 요청 및 클라이언트 ID 저장
        if (startWiFiScan()) {
          clienid.insert(client->id());
        } else {
          JsonDocument doc; // JSON 문서 객체 생성
          deserializeJson(doc, scanResult); // 이전 탐색 결과 JSON 문자열을 문서 객체로 변환

          // 남은 Wi-Fi 재탐색 대기 시간(초)을 JSON에 추가
          doc["wait"] = getScanWait();

          // 수정된 JSON 데이터를 문자열로 변환
          String waitResult;
          serializeJson(doc, waitResult);

          // 쿨타임 중 이전 탐색 결과 전송
          client->text(waitResult);

        }
      }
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
void handleLED(AsyncWebServerRequest *request) {

  // HTTP 요청에 "value"라는 매개변수가 존재하지 않는 경우
  if (!request->hasParam("value")) {

    // 요청을 보낸 클라이언트에 HTTP 400 오류 응답을 JSON 형식으로 전송
    request->send(400, "application/json; charset=utf-8",
                  "{\"success\":false,\"message\":\"value 파라미터 없음\"}");
    return;
  }

  // "value" 매개변수 객체를 가져오고, 저장된 문자열을 정수로 변환
  int brightness = request->getParam("value")->value().toInt();

  // Arduino로 LED 밝기 제어 명령 전송
  setLedBrightness(brightness);

  // LED 제어 명령이 접수되었음을 HTTP 202 상태 코드와 JSON 형식으로 응답
  request->send(202, "application/json; charset=utf-8",
                "{\"pending\":true,\"message\":\"LED 제어 명령 전송 완료\"}");
}

// Wi-Fi 연결 상태 확인 및 JSON 형식으로 응답 전송
void handleWiFiStatus(AsyncWebServerRequest *request) {

  // Wi-Fi가 연결되지 않은 상태를 기준으로 초기값 설정
  String wifiStatus = "연결 되지 않음";
  String ipAddress = "N/A";
  String WiFiSSID = "N/A";

  // 외부 Wi-Fi에 연결된 경우 연결 상태, IP 주소, SSID 정보 갱신
  if (isWiFiConnected()) {
    wifiStatus = "연결됨";
    ipAddress = WiFi.localIP().toString();
    WiFiSSID = WiFi.SSID();
  }

  // Wi-Fi 연결 상태, IP 주소, SSID를 JSON 형식의 문자열로 구성
  String json = "{";
  json += "\"status\": \"" + wifiStatus + "\",";
  json += "\"ip\": \"" + ipAddress + "\",";
  json += "\"ssid\": \"" + WiFiSSID + "\"";
  json += "}";

  // Wi-Fi 연결 상태를 요청한 클라이언트에 HTTP 200 상태 코드와 JSON 데이터 전송
  request->send(200, "application/json; charset=utf-8", json);
}

// AP 상태 정보 전송
void handleAPStatus(AsyncWebServerRequest *request) {
  JsonDocument doc;
  doc["ssid"] = WiFi.softAPSSID();
  doc["ip"] = WiFi.softAPIP().toString();

  String json;
  serializeJson(doc, json);

  request->send(200, "application/json; charset=utf-8", json);
}

// 웹페이지에서 전송한 SSID 및 비밀번호 수신 및 처리
void handleWiFiSettings(AsyncWebServerRequest *request, JsonVariant &json) {

  // 전달받은 JSON 데이터를 JSON 객체 형식으로 변환
  JsonObject doc = json.as<JsonObject>();

  // JSON 객체에서 "ssid"에 해당하는 값을 문자열로 변환하고 비어 있는지 확인
  if (doc["ssid"].as<String>().isEmpty()) {
    // SSID가 비어 있는 경우 HTTP 400 오류 응답 전송
    request->send(400, "application/json; charset=utf-8",
                "{\"message\":\"SSID가 비어 있습니다.\"}");
    return;
  }

  // JSON 객체에서 SSID와 비밀번호를 문자열로 추출하여 Wi-Fi 연결 정보 변경
  setWiFiSettings(doc["ssid"].as<String>(),
                  doc["password"].as<String>());

  // Wi-Fi 설정 정보가 정상적으로 접수되었음을 HTTP 200 상태 코드와 JSON 형식으로 응답
  request->send(200, "application/json; charset=utf-8",
                "{\"message\":\"Wi-Fi 설정 정보가 접수되었습니다.\"}");
                
}

// 웹페이지에서 전송한 AP 설정 정보 수신 및 처리
void handleAPSettings(AsyncWebServerRequest *request, JsonVariant &json) {

  JsonObject doc = json.as<JsonObject>();

  String ssid = doc["ssid"].as<String>();
  String password = doc["password"].as<String>();

  if (ssid.isEmpty() || ssid.length() > 32 ||
    password.length() < 8 || password.length() > 63) {
    request->send(400, "application/json; charset=utf-8",
                  "{\"message\":\"AP 이름 또는 비밀번호 길이가 올바르지 않습니다.\"}");
    return;
  }

  // JSON 객체에서 SSID와 비밀번호를 문자열로 추출하여 AP 연결 정보 변경
  setAPSettings(doc["ssid"].as<String>(),
                  doc["password"].as<String>());

  // Wi-Fi 설정 정보가 정상적으로 접수되었음을 HTTP 200 상태 코드와 JSON 형식으로 응답
  request->send(200, "application/json; charset=utf-8",
                "{\"message\":\"AP 설정 정보가 접수되었습니다.\"}");
                
}

// 주변 Wi-Fi 탐색 요청 처리
void handleWiFiScan(AsyncWebServerRequest *request) {

  startWiFiScan();

  request->send(202, "application/json; charset=utf-8",
                "{\"message\":\"Wi-Fi 탐색 요청 접수.\"}");
}

// 웹 서버 초기화
void webInit() {

  // 웹페이지 파일이 저장된 LittleFS 파일 시스템 초기화
  LittleFS.begin();

  // 지정된 주소로 HTTP GET 요청이 들어올 경우 호출할 함수 등록
  server.on("/", HTTP_GET, handleRoot); // 메인 웹페이지 제공
  server.on("/script.js", HTTP_GET, handleScript); // JavaScript 파일 제공
  server.on("/style.css", HTTP_GET, handleStyle); // CSS 파일 제공
  server.on("/temperature", HTTP_GET, handleTemperature); // 온습도, LED 밝기 데이터 JSON 형식으로 전송
  server.on("/led", HTTP_GET, handleLED); // LED 밝기 제어 주소 등록
  server.on("/wifi", HTTP_GET, handleRoot); // Wi-Fi 설정 페이지 제공
  server.on("/wifi_status", HTTP_GET, handleWiFiStatus); // Wi-Fi 연결 상태 확인 및 JSON 형식으로 응답 전송

  // WebSocket에서 연결, 연결 해제, 데이터 수신 등의 이벤트 발생 시 호출할 함수 등록
  ws.onEvent(handleEvents);

  // 웹 서버에 WebSocket 객체의 주소를 등록하여 "/ws" 경로의 WebSocket 연결 요청 처리
  server.addHandler(&ws);

  // "/api/wifi" 주소로 수신한 JSON 데이터를 변환하고 handleWiFiSettings()에 전달할 객체 생성
  AsyncCallbackJsonWebHandler *wifiHandler =
      new AsyncCallbackJsonWebHandler("/api/wifi", handleWiFiSettings);

  // AP 상태 정보 응답 주소 등록
  server.on("/ap_status", HTTP_GET, handleAPStatus);

  // JSON 요청 처리 객체가 HTTP POST 방식의 요청만 처리하도록 설정
  wifiHandler->setMethod(HTTP_POST);

  // 생성한 JSON 요청 처리 객체의 주소를 웹 서버에 등록
  server.addHandler(wifiHandler);

  // AP 설정 요청 처리 객체 생성 및 등록
  AsyncCallbackJsonWebHandler *apHandler =
    new AsyncCallbackJsonWebHandler("/api/ap", handleAPSettings);

  apHandler->setMethod(HTTP_POST);
  server.addHandler(apHandler);

  // 등록된 HTTP 및 WebSocket 연결 요청을 처리할 비동기 웹 서버 시작
  server.begin();
  Serial.println("웹 서버 시작");
}

// WebSocket 클라이언트 연결 관리
void webUpdate() {

  // 연결이 종료된 WebSocket 클라이언트를 정리하고,
  // 연결된 클라이언트 수가 최대 허용 개수를 초과하면 오래된 연결을 종료
  ws.cleanupClients();

  // clienid에 저장된 ID가 존재하는가? Wi-Fi 탐색이 종료되었는가?
  if (!clienid.empty() && WiFi.scanComplete() != WIFI_SCAN_RUNNING) {
    scanResult = getWiFiScanResults();

    for (uint32_t id : clienid) {
      ws.text(id, scanResult);
    }

    clienid.clear();
  }
}
