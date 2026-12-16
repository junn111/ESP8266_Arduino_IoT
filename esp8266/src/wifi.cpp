// AP·STA 설정, Wi-Fi 연결 및 자동 재연결
#include "wifi.h" // Wi-Fi 관련 라이브러리 및 함수 선언 참조

// AP 이름 비밀번호 설정
const char* ssid = "ESP8266_TEST";
const char* password = "01234567";

// 연결 정보 저장
String sta_password = "";
String sta_ssid = "";

bool wifiConfigChanged = false;
bool wifiSavePending = false;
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

  if (EEPROM.commit()) {
    // Serial.println("Wi-Fi 설정 정보가 EEPROM에 저장되었습니다.");
  } else {
    // Serial.println("EEPROM 저장 실패");
  }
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

// Wi-Fi 연결 정보 변경
void setWiFiSettings(String newSSID, String newPassword) {

  sta_ssid = newSSID;
  sta_password = newPassword;

  wifiConfigChanged = true;
  wifiSavePending = true;
}

// Wi-Fi 초기화
void wifiInit() {

  EEPROM.begin(256);

  loadWiFiSettings();

  if (!sta_ssid.isEmpty()) {
    wifiConfigChanged = true;
  }

  // ESP8266 자체 Wi-Fi 생성
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(ssid, password);
}

// Wi-Fi 연결 및 상태 관리
void wifiUpdate() {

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