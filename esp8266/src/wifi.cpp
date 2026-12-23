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

// Wi-Fi 연결 상태 확인
bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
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

  EEPROM.commit();
}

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