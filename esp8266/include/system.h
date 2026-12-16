// 시스템 및 UART 관련 라이브러리와 함수 선언
#pragma once

#include <Arduino.h>
#include <ESP8266WiFi.h>

// UART 초기화 및 데이터 수신
void uartInit();
void uartUpdate();

// 웹 서버 초기화 및 요청 처리
void webInit();
void webUpdate();

// 실시간 데이터 연결 및 전송
void connectEventClient(WiFiClient client);
void sendEventData();