#include <Arduino.h> // Arduino 기본 기능 사용
#include <ESP8266WiFi.h> // ESP8266 Wi-Fi 연결 및 AP 설정
#include <ESP8266WebServer.h> // HTTP 웹 서버 구성 및 요청 처리
#include <LittleFS.h> // 내부 플래시 메모리의 파일 읽기 및 관리
#include <ArduinoJson.h> // JSON 데이터 분석 및 생성
#include <EEPROM.h> // EEPROM 데이터 저장 및 읽기 기능 사용

// 웹 서버 설정
ESP8266WebServer server(80);

// 실시간 데이터 전송을 위한 웹 클라이언트
WiFiClient eventClient;

// LED 밝기 제어를 위한 변수
int ledValue = 0;

// UART 수신 데이터 저장
String receiveBuffer = ""; // UART 수신 데이터 버퍼
bool bufferOverflow = false; // 수신 데이터 버퍼 오버플로우 여부

// 온습도 데이터 저장
float temperature = 0.0;
float humidity = 0.0;

*// AP 이름 비밀번호 설정
const char* ssid = "ESP8266_TEST";
const char* password = "01234567";

*// 연결 정보 저장
String sta_password = "";
String sta_ssid = "";

bool wifiConfigChanged = false;
bool wifiSavePending = false;
unsigned long lastWiFiAttempt = 0;

// 메인 웹페이지 제공
void handleRoot()
{
  File file = LittleFS.open("/index.html", "r");

  if (!file) {
    server.send(404, "text/plain; charset=utf-8", "메인 웹페이지를 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "text/html; charset=utf-8");
  file.close();
}

// JavaScript 파일 제공
void handleScript()
{
  File file = LittleFS.open("/script.js", "r");

  if (!file) {
    server.send(404, "text/plain; charset=utf-8", "JavaScript 파일을 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "application/javascript; charset=utf-8");
  file.close();
}

// 온습도, LED 밝기 데이터 JSON 형식으로 전송
void handleTemperature() {
  String json = "{\"temperature\":" + String(temperature) +
                ",\"humidity\":" + String(humidity) +
                ",\"ledValue\":" + String(ledValue) + "}";

  server.send(200, "application/json", json);
}

// 웹페이지 실시간 데이터 수신 연결 설정
void handleEvents() {
  eventClient = server.client(); // 웹 클라이언트 연결 저장

  eventClient.print("HTTP/1.1 200 OK\r\n"); // HTTP 응답 헤더 전송
  eventClient.print("Content-Type: text/event-stream\r\n"); // SSE 형식 지정
  eventClient.print("Cache-Control: no-cache\r\n"); // 캐시 사용 전 재검증 요구
  eventClient.print("Connection: keep-alive\r\n\r\n"); // 연결 유지
}

// 웹페이지에 온습도 및 LED 밝기 데이터 실시간 전송
void sendEventData() {
  if (eventClient.connected()) {
    String json = "{\"temperature\":" + String(temperature) +
                  ",\"humidity\":" + String(humidity) +
                  ",\"ledValue\":" + String(ledValue) + "}";

    eventClient.print("data: " + json + "\n\n"); // SSE 형식으로 데이터 전송
  }
}

// CSS 파일 제공
void handleStyle()
{
  File file = LittleFS.open("/style.css", "r");

  if (!file) {
    server.send(404, "text/plain; charset=utf-8", "CSS 파일을 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "text/css; charset=utf-8");
  file.close();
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
  brightness = constrain(brightness, 0, 255);

  // Arduino로 LED 밝기 제어 명령 전송
  Serial.print("LED:");
  Serial.println(brightness);

  // LED 제어 명령 접수 응답
  server.send(202, "application/json; charset=utf-8",
              "{\"pending\":true,\"message\":\"LED 제어 명령 전송 완료\"}");
}

// Wi-Fi 연결 상태 확인
bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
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

  sta_ssid = doc["ssid"].as<String>();
  sta_password = doc["password"].as<String>();

  wifiConfigChanged = true;
  wifiSavePending = true;

  server.send(200, "application/json; charset=utf-8",
              "{\"message\":\"Wi-Fi 설정 정보가 접수되었습니다.\"}");
}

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

  if (EEPROM.commit()) {
    // Serial.println("Wi-Fi 설정 정보가 EEPROM에 저장되었습니다.");
  } else {
    // Serial.println("EEPROM 저장 실패");
  }
}

*// EEPROM에 저장된 Wi-Fi 연결 정보 복원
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

  for (int p = 34; p <= passwordLength + 33; p++) { // 비밀번호 길이만큼 반복하여 EEPROM에서 읽어옴
    sta_password += (char)EEPROM.read(p); // EEPROM에서 읽어온 값을 문자열에 추가
  }
}

// UART 수신 데이터 처리
void handleSerialData(String data) {

  data.trim();

  // 온도 데이터 처리
  if (data.startsWith("TEMP:")) {
    temperature = data.substring(5).toFloat(); // 실제 적용된 온도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }

  // 습도 데이터 처리
  else if (data.startsWith("HUM:")) {
    humidity = data.substring(4).toFloat(); // 실제 적용된 습도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }
   // LED 밝기 데이터 처리
  else if (data.startsWith("LED_OK:")) {
    ledValue = data.substring(7).toInt(); // 실제 적용된 LED 밝기값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }
}





void setup() {

  Serial.begin(9600);
  LittleFS.begin();

  EEPROM.begin(256);

  loadWiFiSettings();

  if (!sta_ssid.isEmpty()) {
    wifiConfigChanged = true;
  }

  // ESP8266 자체 Wi-Fi 생성
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(ssid, password);

  // 웹페이지 주소 설정
  server.on("/", handleRoot); // 메인 웹페이지 제공
  server.on("/script.js", handleScript); // JavaScript 파일 제공
  server.on("/style.css", handleStyle); // CSS 파일 제공
  server.on("/temperature", handleTemperature);// 온습도, LED 밝기 데이터 JSON 형식으로 전송
  server.on("/events", handleEvents); // 실시간 데이터 전송 주소 등록
  server.on("/led", handleLED); // LED 밝기 제어 주소 등록

  server.on("/wifi", handleRoot); // Wi-Fi 설정 페이지 제공
  server.on("/wifi_status", handleWiFiStatus); // Wi-Fi 연결 상태 확인 및 JSON 형식으로 응답 전송
  server.on("/api/wifi", HTTP_POST, handleWiFiSettings); // Wi-Fi 설정 정보 수신 및 처리

  // 웹 서버 시작
  server.begin();
  Serial.println("웹 서버 시작");
}

void loop() {

  // 웹 서버 요청 처리
  server.handleClient();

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

  // UART 데이터 수신
  while (Serial.available() > 0) {

    char c = Serial.read();

    // 줄바꿈 문자 수신 시 데이터 처리
    if (c == '\n') {

      if (!bufferOverflow) {
        handleSerialData(receiveBuffer);
      }

      receiveBuffer = "";
      bufferOverflow = false;
    }

    // 수신 데이터 누적
    else if (c != '\r' && !bufferOverflow) {

      if (receiveBuffer.length() < 64) {
        receiveBuffer += c;
      }
      else {
        receiveBuffer = "";
        bufferOverflow = true;
      }
    }

    yield();
  }

}
