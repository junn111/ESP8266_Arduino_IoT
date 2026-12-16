// 	온습도 데이터 저장 및 관리
#include "device.h" // 장치 관련 라이브러리 및 함수 선언 참조

// 온습도 데이터 저장
float temperature = 0.0;
float humidity = 0.0;

// 온도 데이터 저장
void setTemperature(float value) {
  temperature = value;
}

// 습도 데이터 저장
void setHumidity(float value) {
  humidity = value;
}

// 온도 데이터 반환
float getTemperature() {
  return temperature;
}

// 습도 데이터 반환
float getHumidity() {
  return humidity;
}