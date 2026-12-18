// 실시간 데이터 연결 및 송수신
#include "system.h" // 시스템 관련 함수 선언 참조
#include "device.h" // 온습도 및 LED 관련 함수 선언 참조
#include "ESPAsyncWebServer.h" // 비동기 웹 서버 라이브러리 참조 

// 실시간 데이터 전송을 위한 WebSocket 객체
extern AsyncWebSocket ws;

// 웹페이지에 온습도 및 LED 밝기 데이터 실시간 전송
void sendEventData() {

  // 온습도 및 LED 밝기 데이터 가져오기
  float temperature = getTemperature(); // 온도 값 가져오기
  float humidity = getHumidity(); // 습도 값 가져오기
  int ledValue = getLedValue(); // LED 밝기 값 가져오기

  // JSON 형식으로 데이터 구성
  String jsonData = "{\"temperature\":" + String(temperature) + ",\"humidity\":" + String(humidity) + ",\"ledValue\":" + String(ledValue) + "}";

  // WebSocket을 통해 클라이언트에 데이터 전송
  ws.textAll(jsonData); // 모든 연결된 클라이언트에 데이터 전송
}
