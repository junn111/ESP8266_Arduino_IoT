// LED 제어 명령 및 밝기 상태 관리
#include "device.h" // 장치 관련 라이브러리 및 함수 선언 참조

// LED 밝기 제어를 위한 변수
int ledValue = 0;

// LED 밝기 데이터 저장
void setLedValue(int value) {
  ledValue = value;
}

// LED 밝기 데이터 반환
int getLedValue() {
  return ledValue;
}

// Arduino로 LED 밝기 제어 명령 전송
void setLedBrightness(int brightness) {
  brightness = constrain(brightness, 0, 255);

  Serial.print("LED:");
  Serial.println(brightness);
}