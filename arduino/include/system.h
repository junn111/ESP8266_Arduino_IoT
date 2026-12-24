// 시스템 초기화, 센서 측정, LED 제어 및 UART 통신 관련 라이브러리와 함수 선언
#pragma once

#include <Arduino.h>
#include <DHT.h>
#include <SoftwareSerial.h>

// 시리얼 통신 객체 참조
extern SoftwareSerial mySerial;

// 시스템 초기화
void uartInit();
void sensorInit();
void ledInit();

// 반복 처리
void uartUpdate();
void sensorUpdate();

// LED 밝기 제어
void handleLEDData(String data);