# UART 통신 프로토콜 및 데이터 처리

Arduino Uno와 ESP8266 간 UART 통신, 수신 데이터 처리, 온습도 데이터 관리 및 LED 제어 명령 처리에 관한 문서이다.

[README로 돌아가기](../README.md#uart-protocol-link)

---

- **Arduino Uno 시리얼 통신 초기화**

  - 파일: `arduino/src/main.cpp`
  - 위치: 전역 변수 선언부 및 `setup()` 함수
  - SoftwareSerial 객체를 생성하고 하드웨어 및 소프트웨어 시리얼 통신 속도를 9600bps로 설정한다.

```cpp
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
```

<br>

- **Arduino Uno UART 데이터 수신 및 버퍼 관리**

  - 파일: `arduino/src/main.cpp`
  - 위치: `loop()` 함수 내부 UART 수신 처리 부분
  - 수신 데이터를 문자 단위로 저장하고 줄바꿈 문자가 수신되면 메시지를 처리한다.
  - 수신 버퍼를 최대 64자로 제한한다.

```cpp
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
```

<br>

- **Arduino Uno LED 제어 명령 처리**

  - 파일: `arduino/src/main.cpp`
  - 위치: `handleSerialData()` 함수
  - `LED:` 접두어를 활용하여 LED 제어 명령을 구분한다.
  - PWM 적용 후 실제 밝기값을 `LED_OK:` 형식으로 반환한다.

```cpp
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
```

<br>

- **Arduino Uno 온습도 측정 및 데이터 전송**

  - 파일: `arduino/src/main.cpp`
  - 위치: `loop()` 함수 내부 온습도 측정 및 전송 부분
  - 2초 주기로 온습도를 측정한다.
  - `TEMP:`와 `HUM:` 접두어를 활용하여 데이터를 구분하고 전송한다.

```cpp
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
```

<br>

- **ESP8266 UART 초기화**

  - 파일: `esp8266/src/uart.cpp`
  - 위치: 헤더 파일 및 전역 변수 선언부, `uartInit()` 함수
  - UART 수신 버퍼와 오버플로우 확인 변수를 선언하고 통신 속도를 설정한다.

```cpp
// UART 송수신 및 수신 데이터 처리
#include "system.h" // 시스템 관련 함수 선언 참조
#include "device.h" // 온습도 및 LED 관련 함수 선언 참조

// UART 수신 데이터 저장
String receiveBuffer = ""; // UART 수신 데이터 버퍼
bool bufferOverflow = false; // 수신 데이터 버퍼 오버플로우 여부

// UART 초기화
void uartInit() {
  Serial.begin(9600);
}
```

<br>

- **ESP8266 UART 수신 및 데이터 관리**

  - 파일: `esp8266/src/uart.cpp`
  - 위치: `uartUpdate()` 함수
  - UART 수신 데이터를 버퍼에 누적하고 완성된 메시지를 처리한다.
  - `yield()`를 활용하여 ESP8266 내부 작업의 처리 기회를 제공한다.

```cpp
// UART 데이터 수신 및 관리
void uartUpdate() {

  // UART 데이터 수신
  while (Serial.available() > 0) {
    char c = Serial.read();

    // 줄바꿈 문자 수신 시 데이터 처리
    if (c == '\n') {

      if (!bufferOverflow) {
        handleSerialData(receiveBuffer);
      }

      receiveBuffer = "";
      bufferOverflow = false;
    }

    // 수신 데이터 누적
    else if (c != '\r' && !bufferOverflow) {

      if (receiveBuffer.length() < 64) {
        receiveBuffer += c;
      }
      else {
        receiveBuffer = "";
        bufferOverflow = true;
      }
    }

    yield();
  }
}
```

<br>

- **ESP8266 UART 수신 데이터 분류**

  - 파일: `esp8266/src/uart.cpp`
  - 위치: `handleSerialData()` 함수
  - 메시지의 접두어에 따라 온도, 습도, LED 밝기값을 구분하여 저장한다.
  - 데이터 갱신 후 웹페이지로 실시간 전송한다.

```cpp
// UART 수신 데이터 처리
void handleSerialData(String data) {

  data.trim();

  // 온도 데이터 처리
  if (data.startsWith("TEMP:")) {
    setTemperature(data.substring(5).toFloat()); // 실제 적용된 온도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }

  // 습도 데이터 처리
  else if (data.startsWith("HUM:")) {
    setHumidity(data.substring(4).toFloat()); // 실제 적용된 습도값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }

  // LED 밝기 데이터 처리
  else if (data.startsWith("LED_OK:")) {
    setLedValue(data.substring(7).toInt()); // 실제 적용된 LED 밝기값 저장
    sendEventData(); // 갱신된 데이터를 웹페이지로 전송
  }
}
```

<br>

- **ESP8266 온습도 데이터 저장 및 관리**

  - 파일: `esp8266/src/sensor.cpp`
  - 위치: 전체 코드
  - 온습도 데이터 저장 함수와 반환 함수를 분리하여 다른 모듈에서 사용할 수 있도록 구성한다.

```cpp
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
```

<br>

- **ESP8266 LED 제어 명령 전송 및 밝기값 관리**

  - 파일: `esp8266/src/led.cpp`
  - 위치: 전체 코드
  - LED 제어 요청값과 실제 적용값을 분리하여 관리한다.
  - Arduino Uno로 밝기 제어 명령을 전송하고, 반환받은 실제 밝기값을 저장한다.

```cpp
// LED 제어 명령 및 밝기 상태 관리
#include "device.h" // 장치 관련 라이브러리 및 함수 선언 참조

// LED 밝기 제어를 위한 변수
int ledValue = 0;

// LED 밝기 데이터 저장
void setLedValue(int value) {
  ledValue = value;
}

// LED 밝기 데이터 반환
int getLedValue() {
  return ledValue;
}

// Arduino로 LED 밝기 제어 명령 전송
void setLedBrightness(int brightness) {
  brightness = constrain(brightness, 0, 255);

  Serial.print("LED:");
  Serial.println(brightness);
}
```

[README로 돌아가기](../README.md#uart-protocol-link)
