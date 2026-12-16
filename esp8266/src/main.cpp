// 전체 초기화 및 기능별 함수 호출
#include "system.h" // 시스템 관련 함수 선언 참조
#include "wifi.h" // Wi-Fi 관련 함수 선언 참조

void setup() {

  uartInit(); // UART 초기화
  wifiInit(); // Wi-Fi 및 EEPROM 초기화
  webInit(); // 웹 서버 및 LittleFS 초기화
}

void loop() {

  webUpdate(); // 웹 서버 요청 처리
  wifiUpdate(); // Wi-Fi 연결 및 상태 관리
  uartUpdate(); // UART 데이터 수신 및 처리
}