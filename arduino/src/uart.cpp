// UART 통신 초기화, 수신 버퍼 관리 및 수신 명령 처리
#include "system.h"

const int TX_PIN = 6; // 아두이노 TX
const int RX_PIN = 7; // 아두이노 RX
SoftwareSerial mySerial(RX_PIN, TX_PIN); // 소프트웨어 시리얼 객체 생성

// UART 수신 데이터 저장
String receiveBuffer = "";
bool bufferOverflow = false;

void uartInit() {
  Serial.begin(9600);
  mySerial.begin(9600);
}

 // UART 수신 데이터 처리
void handleSerialData(String data) {
    data.trim(); // 수신 문자열 앞뒤 공백 제거

    // LED 밝기 제어
    handleLEDData(data);

    if (data.startsWith("DEBUG:")) {
    Serial.println(data); // 디버그 메시지 출력
  }}

void uartUpdate() {
     // ESP8266으로부터 수신된 데이터가 있는지 확인
  while (Serial.available() > 0) {
    char c = Serial.read();
    Serial.print(c); // UART 수신 문자 확인
  

     // 줄바꿈 문자 수신 시 데이터 처리
    if (c == '\n') {

       // 수신 버퍼가 오버플로우되지 않은 경우에만 데이터 처리
      if (!bufferOverflow) {
        handleSerialData(receiveBuffer);
      }

       // 수신 버퍼 초기화 및 오버플로우 플래그 초기화
      receiveBuffer = "";
      bufferOverflow = false;
    }

    // 수신 데이터 누적
    else if (c != '\r' && !bufferOverflow) {

       // 수신 버퍼가 64자를 초과하지 않도록 제한
      if (receiveBuffer.length() < 64) {
        receiveBuffer += c;
      }
       // 수신 버퍼가 64자를 초과하면 버퍼 초기화 및 오버플로우 플래그 설정
      else {
        receiveBuffer = "";
        bufferOverflow = true;
      }
    }
  }
}