# HTTP API 및 WebSocket 통신

ESP8266의 비동기 웹 서버 구성, HTTP 요청 처리, WebSocket 기반 실시간 양방향 통신, 주변 Wi-Fi 탐색 및 STA/AP 설정 관리에 관한 문서이다.

[README로 돌아가기](../README.md#api-link)

---

- **비동기 웹 서버 및 WebSocket 객체 생성**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: 헤더 파일 및 전역 객체 선언부
  - HTTP 통신을 위한 80번 포트 웹 서버와 `/ws` 경로의 WebSocket 객체를 생성한다.

```cpp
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
```

<br>

- **웹 서버 초기화 및 요청 처리 함수 등록**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `webInit()` 함수
  - LittleFS를 초기화하고 HTTP 요청 경로와 처리 함수를 등록한다.
  - WebSocket 이벤트 처리 및 JSON 기반 POST 요청 처리 객체를 등록한다.

```cpp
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
```

<br>

- **LittleFS 기반 웹페이지 제공**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleRoot()` 함수
  - LittleFS에 저장된 HTML 파일의 존재 여부를 확인하고 웹페이지를 제공한다.
  - JavaScript 및 CSS 파일도 동일한 방식으로 제공한다.

```cpp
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
```

<br>

- **JavaScript 및 CSS 파일 제공**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleScript()` 및 `handleStyle()` 함수
  - LittleFS에 저장된 JavaScript 및 CSS 파일의 존재 여부를 확인한다.
  - 파일이 존재하면 해당 콘텐츠 유형으로 전송하고, 존재하지 않으면 HTTP 404 오류를 반환한다.

```cpp
// JavaScript 파일 제공
void handleScript(AsyncWebServerRequest *request) {

  if (!LittleFS.exists("/script.js")) {
    request->send(404, "text/plain; charset=utf-8", "JavaScript 파일을 찾을 수 없습니다.");
    return;
  }

  request->send(LittleFS, "/script.js", "application/javascript; charset=utf-8");
}
```

```cpp
// CSS 파일 제공
void handleStyle(AsyncWebServerRequest *request) {

  if (!LittleFS.exists("/style.css")) {
    request->send(404, "text/plain; charset=utf-8", "CSS 파일을 찾을 수 없습니다.");
    return;
  }

  request->send(LittleFS, "/style.css", "text/css; charset=utf-8");
}
```

<br>

- **초기 온습도 및 LED 데이터 조회**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleTemperature()` 함수
  - 웹페이지 최초 접속 시 `/temperature` 요청을 통해 현재 저장된 온습도 및 LED 밝기값을 JSON 형식으로 제공한다.

```cpp
// 온습도, LED 밝기 데이터 JSON 형식으로 전송
void handleTemperature(AsyncWebServerRequest *request) {
  String json = "{\"temperature\":" + String(getTemperature()) +
                ",\"humidity\":" + String(getHumidity()) +
                ",\"ledValue\":" + String(getLedValue()) + "}";

  request->send(200, "application/json", json);
}
```

<br>

- **HTTP 기반 LED 밝기 제어**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleLED()` 함수
  - HTTP 요청의 value 매개변수를 확인하고 LED 밝기값을 추출한다.
  - Arduino Uno로 LED 밝기 제어 명령을 전송한다.
  - 최종 웹페이지에서는 WebSocket 방식으로 LED를 제어하지만 기존 HTTP 요청 처리 기능도 유지하였다.

```cpp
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
```

<br>

- **WebSocket 기반 실시간 데이터 전송**

  - 파일: `esp8266/src/websocket.cpp`
  - 위치: 전체 코드
  - 현재 저장된 온습도 및 LED 밝기값을 JSON 문자열로 구성한다.
  - `ws.textAll()`을 활용하여 연결된 모든 WebSocket 클라이언트에 데이터를 전송한다.

```cpp
// 실시간 데이터 연결 및 송수신
#include "system.h" // 시스템 관련 함수 선언 참조
#include "device.h" // 온습도 및 LED 관련 함수 선언 참조
#include "ESPAsyncWebServer.h" // 비동기 웹 서버 라이브러리 참조 

// 실시간 데이터 전송을 위한 WebSocket 객체
extern AsyncWebSocket ws;

// 웹페이지에 온습도 및 LED 밝기 데이터 실시간 전송
void sendEventData() {

  // 온습도 및 LED 밝기 데이터 가져오기
  float temperature = getTemperature(); // 온도 값 가져오기
  float humidity = getHumidity(); // 습도 값 가져오기
  int ledValue = getLedValue(); // LED 밝기 값 가져오기

  // JSON 형식으로 데이터 구성
  String jsonData = "{\"temperature\":" + String(temperature) + ",\"humidity\":" + String(humidity) + ",\"ledValue\":" + String(ledValue) + "}";

  // WebSocket을 통해 클라이언트에 데이터 전송
  ws.textAll(jsonData); // 모든 연결된 클라이언트에 데이터 전송
}
```

<br>

- **WebSocket 연결 및 데이터 수신 이벤트 처리**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleEvents()` 함수
  - 클라이언트 연결 및 연결 해제 이벤트를 처리한다.
  - 완전한 단일 텍스트 프레임인지 확인한 후 LED 제어 명령과 Wi-Fi 탐색 요청을 구분한다.
  - 탐색 요청자의 클라이언트 ID를 관리하고 재탐색 제한 시간 동안 이전 탐색 결과를 반환한다.

```cpp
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
```

<br>

- **WebSocket 클라이언트 및 탐색 결과 관리**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `webUpdate()` 함수
  - 연결이 종료된 클라이언트를 정리한다.
  - Wi-Fi 탐색이 종료되면 저장된 클라이언트 ID를 활용하여 결과를 개별 전송한다.

```cpp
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
```

<br>

- **HTTP 기반 주변 Wi-Fi 탐색 요청 처리**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleWiFiScan()` 함수
  - 주변 Wi-Fi 탐색 함수를 호출하고 HTTP 202 상태 코드로 요청 접수 결과를 반환한다.
  - 최종 구현에서는 WebSocket을 통해 탐색 요청을 처리하며, 해당 함수는 HTTP 요청 경로에 등록하지 않았다.

```cpp
// 주변 Wi-Fi 탐색 요청 처리
void handleWiFiScan(AsyncWebServerRequest *request) {

  startWiFiScan();

  request->send(202, "application/json; charset=utf-8",
                "{\"message\":\"Wi-Fi 탐색 요청 접수.\"}");
}
```

<br>

- **Wi-Fi 관련 라이브러리 및 전역 변수 선언**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: 헤더 파일 및 전역 변수 선언부
  - STA 및 AP 연결 정보를 저장할 변수를 선언한다.
  - 설정 변경, EEPROM 저장 및 자동 재연결 처리를 위한 상태 변수와 시간 변수를 선언한다.

```cpp
// AP·STA 설정, Wi-Fi 연결 및 자동 재연결
#include "wifi.h" // Wi-Fi 관련 라이브러리 및 함수 선언 참조
#include <ArduinoJson.h>

// 자체 AP 연결 정보
String ap_ssid = "ESP8266_TEST";
String ap_password = "01234567";

// 연결 정보 저장
String sta_password = "";
String sta_ssid = "";

bool wifiConfigChanged = false;
bool wifiSavePending = false;
unsigned long apChangeTime = 0;

bool apConfigChanged = false;
bool apSavePending = false;
unsigned long lastWiFiAttempt = 0;
```

<br>

- **외부 Wi-Fi 연결 상태 확인**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `isWiFiConnected()` 함수
  - ESP8266의 외부 Wi-Fi 연결 상태를 확인하여 연결 여부를 반환한다.

```cpp
// Wi-Fi 연결 상태 확인
bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}
```

<br>

- **비동기 Wi-Fi 탐색 및 재탐색 제한**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `lastScanTime` 선언부, `startWiFiScan()` 및 `getScanWait()` 함수
  - 탐색 중 중복 실행을 방지하고 이전 탐색 완료 후 30초 동안 재탐색을 제한한다.
  - 남은 재탐색 대기 시간을 초 단위로 계산한다.

```cpp
// 탐색 시간 
unsigned long lastScanTime = 0;

// 주변 와이파이 탐색기
bool startWiFiScan() {

  // 탐색 중 중복 실행 방지
  if (WiFi.scanComplete() == WIFI_SCAN_RUNNING) {
    return true;
  }

  // 이전 탐색 완료 후 30초 동안 재탐색 제한
  if (millis() - lastScanTime < 30000 && lastScanTime != 0) {
    return false;
  }

  // 이전 탐색 결과 삭제
  WiFi.scanDelete();

  // 주변 Wi-Fi 비동기 탐색 시작
  WiFi.scanNetworks(true);
  return true;
}

// 주변 Wi-Fi 재탐색 대기 시간 계산
unsigned long getScanWait() {
  unsigned long elapsed = millis() - lastScanTime;

  if (lastScanTime == 0 || elapsed >= 30000) {
    return 0;
  }

  return (30000 - elapsed + 999) / 1000;
}
```

<br>

- **주변 Wi-Fi 탐색 결과 JSON 구성**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `getWiFiScanResults()` 함수
  - 탐색 상태 및 발견된 Wi-Fi 개수를 확인한다.
  - Wi-Fi 이름과 신호 세기를 JSON 배열로 구성한다.

```cpp
// 주변 Wi-Fi 탐색 결과 처리
String getWiFiScanResults() {

  String jsonwifi;

  // 현재 탐색 상태 확인
  int n = WiFi.scanComplete();

  JsonDocument doc; // 전체 JSON 데이터를 담을 공간 생성
  JsonArray list = doc["wifi"].to<JsonArray>(); // 여러 Wi-Fi를 담을 목록 생성

  if (n == WIFI_SCAN_RUNNING) {
    doc["status"] = n;
    // Serial.print("스캔 대기중...");
  } else if (n == -2) {
    doc["status"] = n;
    // Serial.print(" 스캔 실패! ");
  } else if (n >= 0) {
    doc["status"] = n;
    // Serial.print(" 스캔 성공! "); 

    for (int i = 0; i < n; i++) {
      String ssid = WiFi.SSID(i);
      int32_t rssi = WiFi.RSSI(i);

      JsonObject item = list.add<JsonObject>(); // 각각의 Wi-Fi 이름과 신호 세기 저장

      item["ssid"] = ssid;
      item["rssi"] = rssi;

    }

  lastScanTime = millis();

  }
  serializeJson(doc, jsonwifi); // 모든 Wi-Fi 정보를 수집한 후 문자열 변환
  return jsonwifi;
}
```

<br>

- **외부 Wi-Fi 연결 상태 조회**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleWiFiStatus()` 함수
  - 외부 Wi-Fi 연결 상태, SSID 및 IP 주소를 JSON 형식으로 제공한다.

```cpp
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
```

<br>

- **자체 AP 상태 조회**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleAPStatus()` 함수
  - 현재 동작 중인 자체 AP의 이름과 IP 주소를 JSON 형식으로 제공한다.

```cpp
// AP 상태 정보 전송
void handleAPStatus(AsyncWebServerRequest *request) {
  JsonDocument doc;
  doc["ssid"] = WiFi.softAPSSID();
  doc["ip"] = WiFi.softAPIP().toString();

  String json;
  serializeJson(doc, json);

  request->send(200, "application/json; charset=utf-8", json);
}
```

<br>

- **외부 Wi-Fi 설정 요청 처리**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleWiFiSettings()` 함수
  - POST 요청으로 전달된 JSON에서 SSID와 비밀번호를 추출한다.
  - SSID가 비어 있는지 확인한 후 연결 정보 변경을 요청한다.

```cpp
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
```

<br>

- **자체 AP 설정 요청 처리**

  - 파일: `esp8266/src/web_server.cpp`
  - 위치: `handleAPSettings()` 함수
  - AP 이름의 길이와 비밀번호 길이를 검사한다.
  - 입력 조건을 만족하면 자체 AP 설정 정보 변경을 요청한다.

```cpp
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
```

<br>

- **STA/AP 설정 변경 요청 관리**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `setWiFiSettings()` 및 `setAPSettings()` 함수
  - 전달받은 이름 및 비밀번호를 저장하고 설정 변경 플래그를 활성화한다.
  - AP 설정 변경 요청 시간을 기록한다.

```cpp
// Wi-Fi 연결 정보 변경
void setWiFiSettings(String newSSID, String newPassword) {

  sta_ssid = newSSID;
  sta_password = newPassword;

  wifiConfigChanged = true;
  wifiSavePending = true;
}

// AP 연결 정보 변경
void setAPSettings(String newSSID, String newPassword) {

  ap_ssid = newSSID;
  ap_password = newPassword;

  apConfigChanged = true;
  apSavePending = true;
  apChangeTime = millis();
}
```

<br>

- **Wi-Fi 및 EEPROM 초기화**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `wifiInit()` 함수
  - 256바이트의 EEPROM 영역을 초기화하고 저장된 STA/AP 설정을 복원한다.
  - AP 및 STA 동시 동작 모드를 설정하고 자체 AP를 생성한다.

```cpp
// Wi-Fi 초기화
void wifiInit() {

  EEPROM.begin(256);

  loadWiFiSettings(); // 저장된 STA 설정 복원
  loadAPSettings();   // 저장된 AP 설정 복원

  if (!sta_ssid.isEmpty()) {
    wifiConfigChanged = true;
  }

  // AP 및 STA 동시 동작 설정
  WiFi.mode(WIFI_AP_STA);

  // ESP8266 자체 Wi-Fi 생성
  WiFi.softAP(ap_ssid.c_str(), ap_password.c_str());
}
```

<br>

- **Wi-Fi 연결 및 STA/AP 설정 변경 처리**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `wifiUpdate()` 함수
  - AP 설정 변경 요청 후 1초가 지나면 설정을 적용한다.
  - 외부 Wi-Fi 연결이 끊어진 경우 10초 간격으로 재연결을 시도한다.
  - AP 설정 적용 또는 외부 Wi-Fi 연결에 성공하면 해당 설정 정보를 EEPROM에 저장한다.

```cpp
// Wi-Fi 연결 및 상태 관리
void wifiUpdate() {

  // AP 설정 변경 처리
  if (apConfigChanged && millis() - apChangeTime >= 1000) {

    // AP 생성 및 EEPROM 저장 처리
    if (WiFi.softAP(ap_ssid.c_str(), ap_password.c_str())) {
      saveAPSettings();
    }
  apConfigChanged = false;
  apSavePending = false;

  }

  // Wi-Fi 설정 변경 시 처리
  if (wifiConfigChanged == true) {

    WiFi.disconnect();
    WiFi.begin(sta_ssid.c_str(), sta_password.c_str());

    wifiConfigChanged = false;
    lastWiFiAttempt = millis();
  }

  // Wi-Fi 자동 재연결
  if (millis() - lastWiFiAttempt >= 10000 &&
      !isWiFiConnected() && !sta_ssid.isEmpty()) {

    WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
    lastWiFiAttempt = millis();
  }

  // Wi-Fi 연결 정보 저장
  if (isWiFiConnected() && wifiSavePending) {

    saveWiFiSettings();
    wifiSavePending = false;
  }
}
```

<br>

- **STA 설정 정보 EEPROM 저장 및 복원**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `saveWiFiSettings()` 및 `loadWiFiSettings()` 함수
  - 외부 Wi-Fi의 SSID 및 비밀번호를 EEPROM의 0~96번 주소에 저장한다.
  - ESP8266 재부팅 시 저장된 문자열의 길이를 확인하여 기존 외부 Wi-Fi 연결 정보를 복원한다.

```cpp
// Wi-Fi 연결 정보 EEPROM 저장
void saveWiFiSettings() {

  if (sta_ssid.length() > 32 || sta_password.length() > 63) {
    return;
  }

  EEPROM.write(0, sta_ssid.length());
  EEPROM.write(33, sta_password.length());

  for (int i = 0; i < sta_ssid.length(); i++) {
    EEPROM.write(i + 1, sta_ssid[i]);
  }

  for (int j = 0; j < sta_password.length(); j++) {
    EEPROM.write(j + 34, sta_password[j]);
  }

  EEPROM.commit();
}
```

```cpp
// EEPROM에 저장된 Wi-Fi 연결 정보 복원
void loadWiFiSettings() {

  int ssidLength = EEPROM.read(0);
  int passwordLength = EEPROM.read(33);

  if (ssidLength <= 0 || ssidLength > 32) {
    return;
  }
  else if (passwordLength > 63) {
    return;
  }

  sta_ssid = "";

  for (int l = 1; l <= ssidLength; l++) {
    sta_ssid += (char)EEPROM.read(l);
  }

  sta_password = "";

  for (int p = 34; p <= passwordLength + 33; p++) {
    sta_password += (char)EEPROM.read(p);
  }
}
```

<br>

- **AP 설정 정보 EEPROM 저장 및 복원**

  - 파일: `esp8266/src/wifi.cpp`
  - 위치: `saveAPSettings()` 및 `loadAPSettings()` 함수
  - 기존 STA 설정 정보와 중복되지 않도록 EEPROM의 97~193번 주소를 사용한다.
  - AP 이름과 비밀번호의 길이를 저장하고 해당 길이를 기준으로 문자열을 복원한다.

| 저장 정보 | STA 주소 | AP 주소 |
| --- | --- | --- |
| SSID 길이 | 0 | 97 |
| SSID | 1~32 | 98~129 |
| 비밀번호 길이 | 33 | 130 |
| 비밀번호 | 34~96 | 131~193 |

```cpp
// AP 설정 정보 EEPROM 저장
void saveAPSettings() {

  if (ap_ssid.length() == 0 || ap_ssid.length() > 32 ||
    ap_password.length() < 8 || ap_password.length() > 63) {
  return;
  }

  EEPROM.write(97, ap_ssid.length());
  EEPROM.write(130, ap_password.length());

  for (int i = 0; i < ap_ssid.length(); i++) {
    EEPROM.write(i + 98, ap_ssid[i]);
  }

  for (int j = 0; j < ap_password.length(); j++) {
    EEPROM.write(j + 131, ap_password[j]);
  }

  EEPROM.commit();
}
```

```cpp
// EEPROM에 저장된 AP 연결 정보 복원
void loadAPSettings() {

  int ssidLength = EEPROM.read(97);
  int passwordLength = EEPROM.read(130);

  if (ssidLength <= 0 || ssidLength > 32) {
    return;
  }
  else if (passwordLength < 8 || passwordLength > 63) {
    return;
  }

  ap_ssid = "";

  for (int l = 98; l <= ssidLength + 97; l++) {
    ap_ssid += (char)EEPROM.read(l);
  }

  ap_password = "";

  for (int p = 131; p <= passwordLength + 130; p++) {
    ap_password += (char)EEPROM.read(p);
  }
}
```

<br>

---

[README로 돌아가기](../README.md#api-link)