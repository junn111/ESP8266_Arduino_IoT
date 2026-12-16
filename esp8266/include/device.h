// 	온습도 및 LED 관련 라이브러리와 함수 선언
#pragma once

#include <Arduino.h> // Arduino 기본 기능 사용

// 온습도 데이터 관리
void setTemperature(float value);
void setHumidity(float value);
float getTemperature();
float getHumidity();

// LED 밝기 제어 및 상태 관리
void setLedValue(int value);
int getLedValue();
void setLedBrightness(int brightness);
