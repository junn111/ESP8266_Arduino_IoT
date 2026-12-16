// 실시간 데이터 연결 및 송수신
#include "system.h" // 시스템 관련 함수 선언 참조
#include "device.h" // 온습도 및 LED 관련 함수 선언 참조

// 실시간 데이터 전송을 위한 웹 클라이언트
WiFiClient eventClient;

// 웹페이지 실시간 데이터 수신 연결 설정
void connectEventClient(WiFiClient client) {

  eventClient = client; // 웹 클라이언트 연결 저장

  eventClient.print("HTTP/1.1 200 OK\r\n"); // HTTP 응답 헤더 전송
  eventClient.print("Content-Type: text/event-stream\r\n"); // SSE 형식 지정
  eventClient.print("Cache-Control: no-cache\r\n"); // 캐시 사용 전 재검증 요구
  eventClient.print("Connection: keep-alive\r\n\r\n"); // 연결 유지
}

// 웹페이지에 온습도 및 LED 밝기 데이터 실시간 전송
void sendEventData() {

  if (eventClient.connected()) {
    String json = "{\"temperature\":" + String(getTemperature()) +
                  ",\"humidity\":" + String(getHumidity()) +
                  ",\"ledValue\":" + String(getLedValue()) + "}";

    eventClient.print("data: " + json + "\n\n"); // SSE 형식으로 데이터 전송
  }
}