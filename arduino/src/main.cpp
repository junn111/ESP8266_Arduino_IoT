// 시스템 초기화 및 기능별 반복 처리
#include "system.h"

void setup() {

  uartInit();   // UART 통신 초기화
  sensorInit(); // DHT22 온습도 센서 초기화
  ledInit();    // LED 출력 핀 초기화

}

void loop() {

  uartUpdate();   // UART 수신 데이터 처리
  sensorUpdate(); // 주기적인 온습도 측정 및 데이터 전송
  
}