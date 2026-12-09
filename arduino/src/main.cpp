#include <Arduino.h>
#include <DHT.h>
#include <SoftwareSerial.h>

const int LED_PIN = 9;
const int DHT22_PIN = 2;
const int TX_PIN = 6; // 아두이노 TX
const int RX_PIN = 7; // 아두이노 RX
SoftwareSerial mySerial(RX_PIN, TX_PIN); // 소프트웨어 시리얼 객체 생성
DHT dht(DHT22_PIN, DHT22);
unsigned long time_a = 0;
int LED_light = 0;

// UART 수신 데이터 저장
String receiveBuffer = "";
bool bufferOverflow = false;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  mySerial.begin(9600);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);
}

 // UART 수신 데이터 처리
void handleSerialData(String data) {
    data.trim(); // 수신 문자열 앞뒤 공백 제거

   // 수신된 데이터가 "LED:"로 시작하는 경우 LED 밝기 제어
  if (data.startsWith("LED:")) {
    LED_light = data.substring(4).toInt(); // LED 밝기 값 추출
    LED_light = constrain(LED_light, 0, 255); // LED 밝기 범위 제한
    analogWrite(LED_PIN, LED_light); // PWM 밝기 적용
    Serial.print("LED_OK:");
    Serial.println(LED_light); // 적용된 밝기값 반환
  }

  if (data.startsWith("DEBUG:")) {
    Serial.println(data); // 디버그 메시지 출력
  }
}

void loop() {

   // ESP8266으로부터 수신된 데이터가 있는지 확인
  while (Serial.available() > 0) {
    char c = Serial.read();
    Serial.print(c); // UART 수신 문자 확인
  

     // 줄바꿈 문자 수신 시 데이터 처리
    if (c == '\n') {

       // 수신 버퍼가 오버플로우되지 않은 경우에만 데이터 처리
      if (!bufferOverflow) {
        handleSerialData(receiveBuffer);
      }

       // 수신 버퍼 초기화 및 오버플로우 플래그 초기화
      receiveBuffer = "";
      bufferOverflow = false;
    }

    // 수신 데이터 누적
    else if (c != '\r' && !bufferOverflow) {

       // 수신 버퍼가 64자를 초과하지 않도록 제한
      if (receiveBuffer.length() < 64) {
        receiveBuffer += c;
      }
       // 수신 버퍼가 64자를 초과하면 버퍼 초기화 및 오버플로우 플래그 설정
      else {
        receiveBuffer = "";
        bufferOverflow = true;
      }
    }
  }

  // 온도 : temp / 습도 : hum
  if (millis() - time_a >= 2000) {
    time_a = millis();

  // 섭씨 온도 측정 후 float 값 반환 
  float temp = dht.readTemperature();

  if (isnan(temp)) {
    Serial.print("TEMP:");
    Serial.println("온도 측정 실패");
    return;
  }

  // 상대습도 측정 후 float 값 반환 
  float hum = dht.readHumidity();

  if (isnan(hum)) {
    Serial.print("HUM:");
    Serial.println("습도 측정 실패");
    return;
  }

  // 결과 출력
  mySerial.print("TEMP:");
  mySerial.println(temp); // 온도 
  
  mySerial.print("HUM:");
  mySerial.println(hum); // 습도 

  
  Serial.print("TEMP:");
  Serial.println(temp); // 온도 
  
  Serial.print("HUM:");
  Serial.println(hum); // 습도 

  }
}
