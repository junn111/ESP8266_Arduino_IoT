#include <Arduino.h> // Arduino 기본 기능 사용
#include <ESP8266WiFi.h> // ESP8266 Wi-Fi 연결 및 AP 설정
#include <ESP8266WebServer.h> // HTTP 웹 서버 구성 및 요청 처리
#include <LittleFS.h> // 내부 플래시 메모리의 파일 읽기 및 관리
#include <ArduinoJson.h> // JSON 데이터 분석 및 생성
#include <EEPROM.h> // EEPROM 데이터 저장 및 읽기 기능 사용

// 웹 서버 설정
ESP8266WebServer server(80);

// LED 밝기 제어를 위한 변수
int ledValue = 0; // LED 밝기 값 저장 변수

// 온습도 데이터 저장
float temperature = 0.0;
float humidity = 0.0;

// AP 이름 비밀번호 설정
const char* ssid = "ESP8266_TEST";
const char* password = "01234567";

 // 연결 정보 저장
String sta_password = "";
String sta_ssid = "";

bool wifiConfigChanged = false; // Wi-Fi 설정 변경 여부 확인 변수
bool wifiSavePending = false; // Wi-Fi 연결 정보의 EEPROM 저장 필요 여부 확인 변수
unsigned long lastWiFiAttempt = 0; // 마지막 Wi-Fi 연결 시도 시간 저장

// 메인 웹페이지 제공
void handleRoot()
{
  File file = LittleFS.open("/index.html", "r"); // LittleFS에서 메인 웹페이지 파일 열기

   // 파일이 존재하지 않으면 404 오류 응답 전송
  if (!file) {
    server.send(404, "text/plain; charset=utf-8", "메인 웹페이지를 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "text/html; charset=utf-8"); // 메인 웹페이지 전송
  file.close();
}

// JavaScript 파일 제공
void handleScript()
{
  File file = LittleFS.open("/script.js", "r"); // LittleFS에서 JavaScript 파일 열기

   // 파일이 존재하지 않으면 404 오류 응답 전송
  if (!file) {
    server.send(404, "text/plain; charset=utf-8", "JavaScript 파일을 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "application/javascript; charset=utf-8"); // JavaScript 파일 전송
  file.close();
}

// 온습도, LED 밝기 데이터 JSON 형식으로 전송
void handleTemperature() {
  String json = "{\"temperature\":" + String(temperature) +
                ",\"humidity\":" + String(humidity) + 
                ",\"ledValue\":" + String(ledValue) + "}";

  server.send(200, "application/json", json); // 온습도 데이터 JSON 형식으로 전송
}

// LED 밝기 제어
void handleLED() {
  if (server.hasArg("value")) {
    int brightness = server.arg("value").toInt(); // LED 밝기 값 수신
    brightness = constrain(brightness, 0, 255); // LED 밝기 범위 제한

    Serial.print("LED:");
    Serial.println(brightness); // Arduino로 LED 밝기 값 전송

     // Arduino로부터 LED 밝기 설정 완료 응답 수신 대기
    unsigned long startTime = millis(); // 시작 시간 기록
    while (millis() - startTime < 1000) { // 1초 동안 Arduino로부터 응답 대기
      if (Serial.available() > 0) {
        String response = Serial.readStringUntil('\n'); // Arduino로부터 응답 수신
        response.trim(); // 응답 문자열 앞뒤 공백 제거
        Serial.println(response); // LED 응답 확인용

       // Arduino로부터 LED 밝기 설정 완료 응답 수신 시 처리
        if (response.startsWith("LED_OK:")) {
          ledValue = response.substring(7).toInt(); // Arduino로부터 수신한 LED 밝기 값 저장
          String json = "{\"success\":true,\"brightness\":" + String(ledValue) + "}"; // JSON 형식으로 응답 생성
          server.send(200, "application/json; charset=utf-8", json); // JSON 형식으로 응답 전송
          return;
        } 
      }
    }
    // Arduino로부터 LED 밝기 설정 완료 응답 수신 실패 시 처리
    String json = "{\"success\":false,\"message\":\"Arduino 응답 없음\"}"; // JSON 형식으로 응답 생성
    server.send(504, "application/json; charset=utf-8", json); // JSON 형식으로 응답 전송
  }
   // LED 밝기 값이 없는 경우 처리
  else {
    String json = "{\"success\":false,\"message\":\"value 파라미터 없음\"}"; // JSON 형식으로 응답 생성
    server.send(400, "application/json; charset=utf-8", json); // JSON 형식으로 응답 전송
  }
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

   // Wi-Fi 연결 상태 확인
  if (isWiFiConnected()) {
    wifiStatus = "연결됨";
    ipAddress = WiFi.localIP().toString(); // 연결된 Wi-Fi의 IP 주소 가져오기
    WiFiSSID = WiFi.SSID(); // 연결된 Wi-Fi의 SSID 가져오기

  }

   // JSON 형식으로 Wi-Fi 상태 정보 생성
  String json = "{";
  json += "\"status\": \"" + wifiStatus + "\",";
  json += "\"ip\": \"" + ipAddress + "\",";
  json += "\"ssid\": \"" + WiFiSSID + "\"";
  json += "}";

  server.send(200, "application/json; charset=utf-8", json); // Wi-Fi 상태 응답 전송

}

 // 웹페이지에서 전송한 SSID 및 비밀번호 수신 및 처리
void handleWiFiSettings() {
  String json = server.arg("plain"); // JSON 형식의 Wi-Fi 설정 데이터 수신
  JsonDocument doc; // ArduinoJson 라이브러리의 JsonDocument 객체 생성
  DeserializationError error = deserializeJson(doc, json); // 수신된 JSON 데이터 파싱

   // JSON 파싱 오류 처리
  if (error) {
    server.send(400, "application/json; charset=utf-8", "{\"message\": \"잘못된 JSON 형식입니다.\"}");
    return;
  }

   // SSID가 비어 있는 경우 처리
  if (doc["ssid"].as<String>().isEmpty()) {
    server.send(400, "application/json; charset=utf-8", "{\"message\": \"SSID가 비어 있습니다.\"}");
    return; 
  }

   // SSID 및 비밀번호 추출
  sta_ssid = doc["ssid"].as<String>();
  sta_password = doc["password"].as<String>();

  wifiConfigChanged = true; // Wi-Fi 설정 변경 여부 표시

  wifiSavePending = true; // Wi-Fi 연결 정보의 EEPROM 저장 필요 여부 확인 변수

  server.send(200, "application/json; charset=utf-8", "{\"message\": \"Wi-Fi 설정 정보가 접수되었습니다.\"}");

}

void saveWiFiSettings() {
  if (sta_ssid.length() > 32 || sta_password.length() > 63) {
    // Serial.println("SSID 또는 비밀번호의 최대 길이를 초과했습니다.");
    return;
  }

  EEPROM.write(0, sta_ssid.length()); // SSID 길이 저장
  EEPROM.write(33, sta_password.length()); // 비밀번호 길이 저장

  for(int i = 0; i < sta_ssid.length(); i++) {
    EEPROM.write(i + 1, sta_ssid[i]); // SSID 문자 저장
  }

  for(int j = 0; j < sta_password.length(); j++) {
    EEPROM.write(j + 34, sta_password[j]); // password 문자 저장
  }

  if (EEPROM.commit()) {
    // Serial.println("Wi-Fi 설정 정보가 EEPROM에 저장되었습니다.");
  } else {
    // Serial.println("EEPROM 저장 실패");
  }
}

// EEPROM에 저장된 Wi-Fi 연결 정보 복원
void loadWiFiSettings() {
  int ssidLength = EEPROM.read(0); // SSID 문자열 길이 읽기
  int passwordLength = EEPROM.read(33); // 비밀번호 문자열 길이 읽기

  // SSID 및 비밀번호 길이 유효성 검사
  if (ssidLength <= 0 || ssidLength > 32) {
    return; // SSID 길이가 유효하지 않으면 함수 종료
  }
  else if (passwordLength > 63) {
    return; // 비밀번호 길이가 유효하지 않으면 함수 종료
  }

  // SSID 문자열 복원
  sta_ssid = ""; // 기존 SSID 초기화
  for (int l = 1; l <= ssidLength; l++) {
    sta_ssid += (char)EEPROM.read(l); // 1번지부터 문자를 읽어 SSID에 추가
  }

  // 비밀번호 문자열 복원
  sta_password = ""; // 기존 비밀번호 초기화
  for (int p = 34; p <= passwordLength + 33; p++) {
    sta_password += (char)EEPROM.read(p); // 34번지부터 문자를 읽어 비밀번호에 추가
  }
}


void setup() {

  Serial.begin(9600);
  LittleFS.begin(); // LittleFS 초기화

  // Serial.println("LittleFS initialized"); // LittleFS 초기화 메시지 출력


  EEPROM.begin(256); // EEPROM 초기화

  loadWiFiSettings();

  // Serial.println("Loaded Wi-Fi settings from EEPROM: SSID = " + sta_ssid);

  if(!sta_ssid.isEmpty()) {
    wifiConfigChanged = true; // Wi-Fi 설정 변경 여부 표시
  }

   // ESP8266 자체 Wi-Fi 생성
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(ssid, password); // Wi-Fi AP 모드 활성화 및 SSID, 비밀번호 설정

   // 웹페이지 주소 설정
  server.on("/", handleRoot); // 루트 경로 접속 시 handleRoot() 함수 호출
  server.on("/script.js", handleScript); // JavaScript 파일 요청 처리
  server.on("/temperature", handleTemperature); // 온습도 데이터 전송 요청 처리
  server.on("/led", handleLED); // LED 밝기 제어 요청 처리

  server.on("/wifi", handleRoot); // 기존 Wi-Fi 페이지 주소에서도 통합 웹페이지 제공
  server.on("/wifi_status", handleWiFiStatus); // Wi-Fi 연결 상태 확인 요청 처리

  server.on("/api/wifi", HTTP_POST, handleWiFiSettings); // Wi-Fi 설정 정보 수신 처리

   // 웹 서버 시작
  server.begin();
   Serial.println("웹 서버 시작"); // 웹 서버 시작 메시지 출력
}

void loop() {

  // 웹 서버 요청 처리
  server.handleClient();

   // Wi-Fi 설정 변경 시 처리
  if (wifiConfigChanged == true) {
    WiFi.disconnect(); // 기존 Wi-Fi 연결 해제
    WiFi.begin(sta_ssid.c_str(), sta_password.c_str()); // 새로운 Wi-Fi 연결 시도
    wifiConfigChanged = false; // 설정 변경 여부 초기화
    lastWiFiAttempt = millis(); // 마지막 연결 시도 시간 갱신
  }

   // 마지막 연결 시도 후 10초 경과 및 Wi-Fi 미연결 시 재연결
  if (millis()- lastWiFiAttempt >= 10000 && !isWiFiConnected() && !sta_ssid.isEmpty()) {
    WiFi.begin(sta_ssid.c_str(), sta_password.c_str()); // Wi-Fi 재연결 시도

    lastWiFiAttempt = millis(); // 마지막 연결 시도 시간 갱신
  }

  if (isWiFiConnected() && wifiSavePending) {
    saveWiFiSettings(); // Wi-Fi 연결 정보 EEPROM 저장
    wifiSavePending = false; // EEPROM 저장 함수 반복 호출 방지
  }

  // Arduino에서 전송한 DHT22 온습도 데이터 수신
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n'); // 수신된 데이터 읽기
    data.trim();

    //Serial.println(data); // 수신 데이터 확인용


     // Arduino로부터 수신된 온도 값 처리
    if (data.startsWith("TEMP:")) {
      temperature = data.substring(5).toFloat(); // 온도 값 추출
      Serial.print("DEBUG: ");
      Serial.println(temperature); // 온도 값 확인용

    }
     // Arduino로부터 수신된 습도 값 처리
    else if (data.startsWith("HUM:")) {
      humidity = data.substring(4).toFloat(); // 습도 값 추출
      Serial.print("DEBUG: ");
      Serial.println(humidity);
    }
     // Arduino로부터 수신된 LED 밝기 값 처리
    else if (data.startsWith("LED_OK:")) {
      ledValue = data.substring(7).toInt(); // LED 밝기 값 추출
    }
  }
}
