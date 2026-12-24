// DHT22 온습도 센서 초기화, 주기적 측정 및 시리얼 데이터 전송
#include "system.h"

const int DHT22_PIN = 2;
DHT dht(DHT22_PIN, DHT22);
unsigned long time_a = 0;

void sensorInit() {
  dht.begin();
}

void sensorUpdate() {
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