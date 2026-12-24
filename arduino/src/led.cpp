// LED 출력 핀 초기화, PWM 밝기 제어 및 적용된 밝기값 반환
#include "system.h"

const int LED_PIN = 9;
int LED_light = 0;

void ledInit() {
  pinMode(LED_PIN, OUTPUT);
}

void handleLEDData(String data) {
   // 수신된 데이터가 "LED:"로 시작하는 경우 LED 밝기 제어
  if (data.startsWith("LED:")) {
    LED_light = data.substring(4).toInt(); // LED 밝기 값 추출
    LED_light = constrain(LED_light, 0, 255); // LED 밝기 범위 제한
    analogWrite(LED_PIN, LED_light); // PWM 밝기 적용
    Serial.print("LED_OK:");
    Serial.println(LED_light); // 적용된 밝기값 반환
  }
}
