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

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  mySerial.begin(9600);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);
}

void loop() {

// ESP8266으로부터 수신된 데이터가 있는지 확인
if (mySerial.available() > 0) {
  String data = mySerial.readStringUntil('\n'); // 수신된 데이터 읽기

 // 수신된 데이터가 "LED:"로 시작하는 경우 LED 밝기 제어
  if (data.startsWith("LED:")) {
    LED_light = data.substring(4).toInt(); // LED 밝기 값 추출
    LED_light = constrain(LED_light, 0, 255); // LED 밝기 범위 제한
    analogWrite(LED_PIN, LED_light); // PWM 밝기 적용
    mySerial.print("LED_OK:");
    Serial.print("LED_OK:");
    Serial.println(LED_light); // 적용된 밝기값 반환
    mySerial.println(LED_light); // 적용된 밝기값 반환
  }
  if (data.startsWith("DEBUG:")) {
    Serial.println(data); // 디버그 메시지 출력

  }
 }

  // put your main code here, to run repeatedly:
  // 온도 : temp / 습도 : hum
  if (millis() - time_a >= 2000) {
    time_a = millis();

  // 섭씨 온도 측정 후 float 값 반환 
  float temp = dht.readTemperature();

  if (isnan(temp)) {
    mySerial.print("TEMP:");
    mySerial.println("온도 측정 실패");
    return;
  }

  // 상대습도 측정 후 float 값 반환 
  float hum = dht.readHumidity();

  if (isnan(hum)) {
    mySerial.print("HUM:");
    mySerial.println("습도 측정 실패");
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
