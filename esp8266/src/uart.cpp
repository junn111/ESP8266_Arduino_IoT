// UART 송수신 및 수신 데이터 처리
#include "system.h" // 시스템 관련 함수 선언 참조
#include "device.h" // 온습도 및 LED 관련 함수 선언 참조

// UART 수신 데이터 저장
String receiveBuffer = ""; // UART 수신 데이터 버퍼
bool bufferOverflow = false; // 수신 데이터 버퍼 오버플로우 여부

// UART 초기화
void uartInit() {
  Serial.begin(9600);
}

// UART 수신 데이터 처리
void handleSerialData(String data) {

  data.trim();

  // 온도 데이터 처리
  if (data.startsWith("TEMP:")) {
    setTemperature(data.substring(5).toFloat()); // 실제 적용된 온도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }

  // 습도 데이터 처리
  else if (data.startsWith("HUM:")) {
    setHumidity(data.substring(4).toFloat()); // 실제 적용된 습도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }

  // LED 밝기 데이터 처리
  else if (data.startsWith("LED_OK:")) {
    setLedValue(data.substring(7).toInt()); // 실제 적용된 LED 밝기값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }
}

// UART 데이터 수신 및 관리
void uartUpdate() {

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