# Arduino 및 ESP8266 기반 IoT 온습도 모니터링 시스템

## 프로젝트 개요

Arduino Uno와 DHT22 센서를 이용하여 실내 온도와 습도를 측정하고,
ESP8266을 통해 웹페이지에서 측정값을 실시간으로 확인하는 IoT 시스템 개발 프로젝트입니다.

웹페이지에서 LED 밝기를 조절하는 기능도 구현하였다.

사용 언어: C++, HTML, CSS, JavaScript

진행 기간: 2026.11.09 ~ 2026.12.24

---

## 1. 프로젝트 개발 환경 및 초기 구성

### 1.1. 프로젝트 생성 및 개발 환경 설정

- VS Code에서 Arduino의 코드 작성, 컴파일 및 업로드를 진행하기 위해 PlatformIO IDE 확장 프로그램을 설치.

<img src="images/01.PNG" alt="PlatformIO IDE 설치 화면" width="600">

<br>

- PlatformIO의 Project Wizard에서 개발 보드를 Arduino Uno로 선택하고, 프레임워크를 Arduino로 설정하여 프로젝트를 생성.

<img src="images/02.PNG" alt="PlatformIO 파일 생성" width="400">

<br>

- DHT22 센서의 온도 및 습도 데이터를 읽기 위해 Adafruit의 DHT sensor library를 설치.

<img src="images/03.PNG" alt="PlatformIO DHT22 라이브러리 설치" width="400">

<br>

- platformio.ini에서 DHT sensor library의 등록 상태를 확인하고, Arduino Uno의 시리얼 데이터를 수신하기 위해 통신 속도(monitor_speed)를 9600bps로 설정.

```ini
[env:uno]
platform = atmelavr
board = uno
framework = arduino
lib_deps = adafruit/DHT sensor library@^1.4.7
monitor_speed = 9600
```

---

## 2. 하드웨어 회로 구성 및 센서 연결

### 2.1. Arduino Uno와 DHT22 센서 연결

- Arduino Uno와 DHT22 센서를 연결하여 온도 및 습도 측정을 위한 회로를 구성.

  - VCC → Arduino Uno 5V
  - DATA → Arduino Uno D2
  - NC → 연결하지 않음
  - GND → Arduino Uno GND
  - 풀업 저항(10kΩ) → VCC와 DATA 사이 연결

<img src="images/04.PNG" alt="Arduino Uno와 DHT22 센서 배선도" width="400">

---

## 3. Arduino 센서 데이터 측정

### 3.1. DHT22 온도 및 습도 측정 코드

- 라이브러리 추가, D2 핀 지정, DHT22 객체 및 측정 시간 변수 선언
```cpp
#include <Arduino.h>
#include <DHT.h>

const int DHT22_PIN = 2;
DHT dht(DHT22_PIN, DHT22);
unsigned long time_a = 0;
```

- 시리얼 통신 속도 설정 및 센서 초기화
```cpp
void setup() {
  Serial.begin(9600);
  dht.begin();
}
```

- millis 함수를 활용한 DHT22 측정 주기 설정
```cpp
if (millis() - time_a >= 2000) {
  time_a = millis();
```

- 센서 데이터 읽기, isnan() 오류 검사, 실패 시 처리
```cpp
    // 섭씨 온도 측정 후 float 값 반환 
  float temp = dht.readTemperature();

  if (isnan(temp)) {
    Serial.println("온도 측정 실패");
    return;
  }

  // 상대습도 측정 후 float 값 반환 
  float hum = dht.readHumidity();

  if (isnan(hum)) {
    Serial.println("습도 측정 실패");
    return;
  }
```

- 시리얼 모니터 출력
```cpp
  // 결과 출력
  Serial.println(temp); // 온도 

  Serial.println(hum); // 습도
}
```

---

## 4. LED 제어 기능

### 4.1. 시리얼 통신을 활용한 LED 밝기 제어


- Arduino Uno와 노란색 LED를 연결하여 PWM 신호를 통한 밝기 제어 회로를 구성.

  - LED 양극(A) → 124옴 저항을 거쳐 Arduino Uno D9
  - LED 음극(C) → Arduino Uno GND
  - 저항(124옴) → 62옴 저항 2개 직렬 연결

<img src="images/05.PNG" alt="Arduino Uno와 DHT22 및 LED 연결 회로" width="400">

<br>

- LED 제어 핀 지정 및 PWM 출력 설정
```cpp
#include <Arduino.h>
#include <DHT.h>

const int LED_PIN = 9;
const int DHT22_PIN = 2;
DHT dht(DHT22_PIN, DHT22);
unsigned long time_a = 0;
int LED_light = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);
}
```

- 시리얼 데이터 수신 및 PWM 밝기 제어
```cpp
 // 수신 버퍼에 도착해 읽을 준비가 된 데이터의 바이트 수 반환
if (Serial.available() > 0) {
  if (Serial.peek() == '\n' || Serial.peek() == '\r') {
    Serial.read(); // 남아 있는 줄바꿈 문자 제거
  } else {
    LED_light = Serial.parseInt(); // 정수값 추출
    LED_light = constrain(LED_light, 0, 255); // 밝기 범위 제한
    analogWrite(LED_PIN, LED_light); // PWM 밝기 적용
    Serial.println(LED_light); // 적용된 밝기값 반환
  }
}
```

---

## 5. PL2303 USB UART Board (type A) 실험

### 5.1. PL2303 USB 연결 및 장치 인식 확인

- PL2303 컴퓨터 USB 포트에 직접 연결 후 PWR 표시등 점등 확인

<img src="images/06.PNG" alt="PL2303 USB 연결 및 PWR 표시등 점등" width="200">

- 장치 관리자 실행, 포트(COM 및 LPT)에 Prolific USB-to-Serial Comm Port (COM숫자)가 있는지 확인

<img src="images/07.PNG" alt="장치 관리자에서 PL2303GS COM 포트 인식 확인" width="400">

- Prolific USB-to-Serial Comm Port (COM숫자)을 더블클릭해서 장치 상태를 확인

<img src="images/08.PNG" alt="PL2303GS 장치 속성 및 정상 작동 상태 확인" width="400">

### 5.2. PL2303 루프백 실험

- TXD와 RXD를 점퍼선으로 연결

<img src="images/09.PNG" alt="TXD와 RXD만 점퍼선으로 연결" width="400">

<br>

1. PL2303을 컴퓨터 USB에 다시 연결

2. VS Code의 PlatformIO(시리얼 모니터) 터미널에서 다음 명령어를 입력하여 해당 COM(숫자) 포트의 시리얼 모니터 실행

   ```powershell
   pio device monitor --port COM16 --baud 9600 
   ```

3. TXD와 RXD 점퍼선 연결 여부에 따른 문자열 표시 확인

   - 연결 시: `test01234` 입력 후 터미널에 동일한 문자열 표시

   - 미연결 시: 입력한 문자열이 터미널에 표시되지 않음

   아래는 점퍼선 연결 상태에서 `test01234`를 입력하여 확인한 실제 터미널 출력 결과

<br>

<img src="images/10.PNG" alt="TXD와 RXD만 점퍼선으로 연결 후 문자열 표시 확인" height="170">

### 5.3. PL2303과 ESP8266(ESP-01S) 연결 준비

- ESP8266(ESP-01S)의 핀 이름 설명 (아래 이미지 기준)

| 위치 | 왼쪽 핀 | 오른쪽 핀 |
|---|---|---|
| 1행 | RX | VCC |
| 2행 | GPIO0 | RST |
| 3행 | GPIO2 | CH_EN |
| 4행 | GND | TX |

- PL2303의 핀 이름 설명 (아래 이미지 기준)

| 위치 | 핀 |
|---|---|
| 1행 | VCCIO |
| 2행 | GND |
| 3행 | TXD <- |
| 4행 | RXD -> |

<img src="images/11.PNG" alt="ESP8266과 PL2303 배선도" height="250" width="600">

<br>

| 색상 | ESP8266 | PL2303 | 연결 조건 |
|---|---|---|---|
| - | GPIO2 | - | 연결하지 않음 |
| 🟤 | RX | TX | 상시 연결 |
| 🟡 | TX | RX | 상시 연결 |
| 🟣 | GPIO0 | - | 펌웨어 업로드 전 파란색 ①과 연결, 일반 실행 시 연결 해제 |
| 🔴 | RST | - | 리셋 버튼을 누를 때만 연결 |
| 🟢 | VCC | VCCIO | 상시 연결 |
| 🟢 | CH_EN | VCCIO | 상시 연결 |
| 🔵① | GND | - | 펌웨어 업로드 전 보라색 선과 연결, 일반 실행 시 연결 해제 |
| 🔵② | GND | - | 리셋 버튼을 누를 때만 연결 |
| 🔵③ | GND | GND | 상시 연결 |

※ 리셋 버튼은 ESP8266의 RST와 GND 사이에 연결하며, 버튼을 누를 때만 두 핀이 연결됩니다. GPIO0은 펌웨어 업로드 시 GND에 연결합니다.

<br>

<img src="images/12.PNG" alt="ESP8266과 PL2303 실물 배선도"  width="600">


※ ESP8266(ESP-01S)의 핀 구성 및 펌웨어 업로드를 위한 배선 연결 방법은 아래 자료를 참고하여 구성하였습니다.

- [ESP8266(ESP-01, ESP-01S) 개요, 업로드하기](https://thinkanother.tistory.com/19)

---

## 6. ESP8266 ESP-01S 실험

### 6.1. ESP8266 기본 동작 확인

- ESP8266(ESP-01S)의 GPIO2를 출력 핀으로 설정하고, 1초 간격으로 LOW/HIGH 상태를 반복하도록 제어 코드 적용

```cpp
#include <Arduino.h>

#define RELAY_PIN 2

// ESP8266 웹 서버 및 UART 기능은 향후 구현합니다.
void setup() {
  Serial.begin(9600);

  digitalWrite(RELAY_PIN, HIGH);
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("Relay ON");
  delay(1000);

  digitalWrite(RELAY_PIN, HIGH);
  Serial.println("Relay OFF");
  delay(1000);
}
```

- PlatformIO에서 `pio run -d esp8266` 명령어를 실행하여 펌웨어 빌드 성공 확인

- PL2303 USB-UART 모듈을 이용하여 ESP-01S에 펌웨어 업로드

- `pio run -d esp8266 -t upload --upload-port COM(숫자)` 명령어를 실행하여 업로드 및 데이터 검증 성공 확인

- ESP-01S를 릴레이 모듈에 장착하고 Arduino Uno의 5V와 GND를 이용하여 전원 공급

- - 릴레이가 작동하지 않았으나, 시리얼 모니터를 통해 ESP-01S의 동작과 파란색 LED가 1초 간격으로 점멸하는 것을 확인하였으며, 이후 릴레이 제어 핀 번호를 잘못 지정한 것이 원인임을 확인

<br>

<img src="images/13.PNG" alt="릴레이 파란 LED 점멸 확인" width="250">

```
Relay ON
Relay OFF
Relay ON
Relay OFF
Relay ON
```

### 6.2. Wi-Fi 통신 실험

ESP8266(ESP-01S)을 AP모드로 설정하여 자체 Wi-Fi 네트워크를 생성하고, HTTP 웹 서버를 통해 스마트폰에서 웹페이지에 접속하는 방식으로 실험을 진행하였다. 별도의 공유기 없이 ESP8266이 직접 Wi-Fi를 제공하며, 스마트폰에서 해당 네트워크에 연결한 후 ESP8266의 IP 주소로 접속하여 통신 동작을 확인하였다.

- ESP8266 Wi-Fi 및 HTTP 웹 서버 라이브러리 추가, Wi-Fi 이름과 비밀번호 설정

```cpp
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "ESP8266_TEST";
const char* password = "********";
```

- HTTP 웹 서버 객체 생성 및 웹페이지 접속 시 표시할 HTML 문구 설정

```cpp
ESP8266WebServer server(80);

void handleRoot() {
  server.send(200, "text/html; charset=utf-8",
              "<h1>ESP8266 Wi-Fi 통신 성공</h1>"
              "<p>웹페이지 접속 확인</p>");
}
```

- 시리얼 통신 속도 설정 및 ESP8266 자체 Wi-Fi 네트워크 생성

```cpp
void setup() {
  Serial.begin(9600);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
```

- 웹페이지 접속 경로 설정 및 HTTP 웹 서버 시작

```cpp
  server.on("/", handleRoot);

  server.begin();
  Serial.println("Web server started");
}
```

- 웹 브라우저의 HTTP 요청 처리

```cpp
void loop() {
  server.handleClient();
}
```

- PlatformIO에서 `pio run -d esp8266` 명령어를 실행하여 펌웨어 빌드

- `pio run -d esp8266 -t upload --upload-port COM16` 명령어로 ESP-01S에 펌웨어 업로드

- 업로드 완료 후 GPIO0과 GND 연결선을 제거하고 리셋 버튼을 눌러 일반 실행 모드로 전환

- 스마트폰에서 `ESP8266_TEST` Wi-Fi 연결 및 IP 주소 `192.168.4.2` 할당 확인

- 스마트폰 웹 브라우저에서 `http://192.168.4.1/` 접속 후 HTML 문구 표시 확인

```text
ESP8266 Wi-Fi 통신 성공
웹페이지 접속 확인
```

※ Wi-Fi 비밀번호는 README.md 공개를 위해 마스킹 처리하였다.

---

## 7. ESP8266 웹 서버 및 웹페이지 구현

### 7.1. HTML 기반 웹페이지 UI 구성

- 기능에 따라 온습도 모니터링 페이지(index.html)와 Wi-Fi 설정 페이지(wifi.html)를 분리하여 구성

**온습도 모니터링 페이지 (index.html)**

<table>
<tr>
<td width="40%" valign="top">

- 온도(°C), 습도(%) 및 LED 밝기 표시 영역 구성

- LED 밝기 조절을 위한 슬라이더 및 숫자 입력칸 구성

- LED 밝기 조절 범위를 0~255로 설정

- LED 밝기를 1 또는 10 단위로 증가·감소시키는 미세 조절 버튼 구성

- LED 밝기 설정값을 적용하기 위한 설정 버튼 구성

</td>
<td width="60%" valign="top">

<img src="images/15.PNG" alt="모니터링 페이지" width="600">

</td>
</tr>
</table>

<br>

**Wi-Fi 설정 페이지 (wifi.html)**

<table>
<tr>
<td width="40%" valign="top">

- 외부 공유기 연결을 위한 SSID 및 비밀번호 입력칸 구성

- 비밀번호 입력 시 입력 문자가 노출되지 않도록 password 속성 적용

- Wi-Fi 설정 정보 제출을 위한 폼 및 설정 버튼 구성

- Wi-Fi 연결 상태, 연결된 공유기의 SSID 및 IP 주소 표시 영역 구성

- Wi-Fi 설정 결과 및 오류 메시지 표시 영역 구성

- 온습도 모니터링 페이지로 이동하기 위한 링크 구성

</td>
<td width="60%" valign="top">

<img src="images/14.PNG" alt="설정 페이지" width="600">

</td>
</tr>
</table>

<br>

**ArduinoJson 라이브러리 설치**

JSON 데이터 분석, SSID 및 비밀번호 추출, JSON 응답 생성 기능을 위한 라이브러리

- PIO Home에서 platformio.ini 파일이 위치한 esp8266 프로젝트 폴더 열기

<img src="images/16.PNG" alt="PlatformIO 프로젝트 폴더 열기" width="600">

<br>

- PlatformIO Libraries에서 ArduinoJson 라이브러리 검색 및 ESP8266 프로젝트에 추가

<img src="images/17.PNG" alt="ArduinoJson 라이브러리 추가" width="600">

<br>

### 7.2. ESP8266 웹 서버 및 웹페이지 연동

**라이브러리 및 웹 서버 설정**

<table>
<tr>
<td width="40%" valign="top">


ESP8266에서 웹 서버를 구축하고 웹페이지를 제공하기 위한 라이브러리 및 서버 초기 설정 코드이다.

- ESP8266 Wi-Fi 통신 기능 사용

- HTTP 웹 서버 구성

- LittleFS 파일 시스템 사용

- HTTP 통신 포트를 80번으로 설정

</td>
<td width="60%" valign="top">


```cpp
 // main.cpp (ESP8266)
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>

ESP8266WebServer server(80);
```

</td>
</tr>
</table>

<br>

**LittleFS 초기화 및 웹페이지 파일 제공**

<table>
<tr>
<td width="40%" valign="top">

ESP8266 내부에 저장된 HTML 파일을 읽어 웹 브라우저의 접속 요청에 응답하기 위한 코드이다.

- 내부 플래시 메모리의 파일 시스템 초기화

- 저장된 index.html 파일 읽기

- 파일이 없을 경우 404 오류 응답

- HTML 파일을 웹 브라우저로 전송

- 전송 완료 후 파일 닫기

</td>
<td width="60%" valign="top">



```cpp
 // main.cpp (ESP8266)
LittleFS.begin();

void handleRoot()
{
  File file = LittleFS.open("/index.html", "r");

  if (!file) {
    server.send(404, "text/plain; charset=utf-8",
                "메인 웹페이지를 찾을 수 없습니다.");
    return;
  }

  server.streamFile(file, "text/html; charset=utf-8");
  file.close();
}
```

</td>
</tr>
</table>

**HTTP 요청 경로 설정**

웹 브라우저의 접속 경로에 따라 해당 요청을 처리할 함수를 연결하기 위한 코드이다.

- server.on()을 활용한 HTTP 요청 경로 등록

- 루트 경로(/)와 handleRoot() 함수 연결

- 메인 페이지 접속 시 HTML 파일 제공

<br>

```cpp
 // main.cpp (ESP8266)
server.on("/", handleRoot);
```


<br>

**웹 서버 실행 및 클라이언트 요청 처리**

<table>
<tr>
<td width="40%" valign="top">

설정된 웹 서버를 실행하고 웹 브라우저에서 발생하는 HTTP 요청을 지속적으로 처리하기 위한 코드이다.

- server.begin()을 활용한 웹 서버 실행

- server.handleClient()를 활용한 클라이언트 요청 처리

- loop()를 통한 지속적인 HTTP 요청 확인

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
void setup()
{
  server.begin();
}

void loop()
{
  server.handleClient();
}
```

</td>
</tr>
</table>

<br>

### 7.3. JavaScript 기반 웹페이지 기능 구현

 <br>

**보류(기능 수정 및 검증 필요)**

<br>

---

## 8. ESP8266 Wi-Fi 연결 기능 구현

### 8.1. AP 및 STA 동시 동작 설정

<table>
<tr>


ESP8266 자체 무선 네트워크와 외부 공유기 연결을 동시에 지원하여 정보 전달 경로를 확보하기 위한 코드이다.

- AP 모드를 통한 자체 무선 네트워크 생성

- STA 모드를 통한 외부 공유기 연결 지원

- WIFI_AP_STA를 활용한 두 모드의 동시 활성화

<br>

```cpp
 // main.cpp (ESP8266)
WiFi.mode(WIFI_AP_STA);
WiFi.softAP(ssid, password);
```

<br>

**AP 연결 정보 설정**

ESP8266 자체 무선 네트워크를 생성하기 위한 연결 정보를 정의하는 코드이다.

- SSID를 통한 무선 네트워크 이름 설정

- 비밀번호를 통한 접속 보안 설정

```cpp
 // main.cpp (ESP8266)
const char* ssid = "ESP8266_TEST";
const char* password = "********";
```

<br>

### 8.2. 외부 공유기 연결 기능

**외부 공유기 연결 처리**

<table>
<tr>
<td width="40%" valign="top">

웹페이지에서 입력받은 Wi-Fi 연결 정보를 활용하여 외부 공유기에 연결하기 위한 코드이다.

- wifiConfigChanged를 통한 설정 변경 여부 확인

- WiFi.disconnect()를 통한 기존 연결 해제

- WiFi.begin()을 활용한 외부 공유기 연결 요청

- 설정 변경 상태를 초기화하여 연결 요청 반복 방지

- millis()를 활용한 연결 요청 시점 기록

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
if (wifiConfigChanged == true) {
  WiFi.disconnect();
  WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
  wifiConfigChanged = false;
  lastWiFiAttempt = millis();
}
```

</td>
</tr>
</table>

<br>

**외부 공유기 연결 정보 수신 및 처리**

<table>
<tr>
<td width="40%" valign="top">

웹페이지에서 입력받은 Wi-Fi 연결 정보를 검사하고 외부 공유기 연결에 필요한 정보를 전달하기 위한 코드이다.

- HTTP 요청으로 전달된 JSON 데이터 수신

- deserializeJson()을 활용한 JSON 데이터 변환

- JSON 형식 오류 및 SSID 입력 여부 검사

- SSID 및 비밀번호를 연결 정보 변수에 저장

- Wi-Fi 설정 변경 상태 활성화

- EEPROM 저장 대기 상태 활성화

- 웹 브라우저에 설정 정보 접수 응답 전송

<br>

**입력 조건별 처리 결과**

| 입력 조건 | 처리 결과 |
| --- | --- |
| 잘못된 JSON 형식 | 요청 거부 |
| SSID 미입력 | 요청 거부 |
| 정상적인 입력 정보 | 연결 정보 저장 및 연결 요청 |

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
void handleWiFiSettings()
{
  String json = server.arg("plain");
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, json);

  if (error) {
    server.send(400, "application/json; charset=utf-8",
      "{\"message\": \"잘못된 JSON 형식입니다.\"}");
    return;
  }

  if (doc["ssid"].as<String>().isEmpty()) {
    server.send(400, "application/json; charset=utf-8",
      "{\"message\": \"SSID가 비어 있습니다.\"}");
    return;
  }

  sta_ssid = doc["ssid"].as<String>();
  sta_password = doc["password"].as<String>();

  wifiConfigChanged = true;
  wifiSavePending = true;

  server.send(200, "application/json; charset=utf-8",
    "{\"message\": \"Wi-Fi 설정 정보가 접수되었습니다.\"}");
}
```

</td>
</tr>
</table>

<br>

### 8.3. Wi-Fi 연결 상태 및 정보 표시

**Wi-Fi 연결 상태 확인**

<table>
<tr>
<td width="40%" valign="top">

ESP8266과 외부 공유기의 Wi-Fi 연결 여부를 확인하기 위한 코드이다.

- WiFi.status()를 활용한 연결 상태 확인

- WL_CONNECTED와 비교하여 연결 여부 판단

- 연결 여부를 true 또는 false로 반환

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
bool isWiFiConnected()
{
  return WiFi.status() == WL_CONNECTED;
}
```

</td>
</tr>
</table>

<br>

**Wi-Fi 연결 정보 전송**

<table>
<tr>
<td width="40%" valign="top">

외부 공유기의 연결 상태 및 네트워크 정보를 웹페이지에 전달하기 위한 코드이다.

- Wi-Fi 미연결 상태의 기본 표시값 설정

- isWiFiConnected()를 활용한 연결 여부 확인

- WiFi.localIP()를 활용한 IP 주소 확인

- WiFi.SSID()를 활용한 연결된 네트워크 이름 확인

- 연결 상태, IP 주소 및 SSID를 JSON 형식으로 구성

- HTTP 응답을 통한 연결 정보 전송

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
void handleWiFiStatus()
{
  String wifiStatus = "연결 되지 않음";
  String ipAddress = "N/A";
  String WiFiSSID = "N/A";

  if (isWiFiConnected()) {
    wifiStatus = "연결됨";
    ipAddress = WiFi.localIP().toString();
    WiFiSSID = WiFi.SSID();
  }

  String json = "{";
  json += "\"status\": \"" + wifiStatus + "\",";
  json += "\"ip\": \"" + ipAddress + "\",";
  json += "\"ssid\": \"" + WiFiSSID + "\"";
  json += "}";

  server.send(200, "application/json; charset=utf-8", json);
}
```

</td>
</tr>
</table>

<br>

**Wi-Fi 연결 정보 수신 및 표시**

<table>
<tr>
<td width="40%" valign="top">

ESP8266의 Wi-Fi 연결 정보를 주기적으로 수신하여 웹페이지에 표시하기 위한 코드이다.

- fetch()를 활용한 Wi-Fi 연결 정보 요청

- 응답 데이터를 JSON 형식으로 변환

- 연결 상태, SSID 및 IP 주소 표시

- 연결 정보 수신 중 발생한 오류 처리

- setInterval()을 활용한 2초 간격 정보 갱신

</td>
<td width="60%" valign="top">

```javascript
 // script.js (ESP8266)
function updateWiFiStatus() {
  fetch('/wifi_status')
    .then(response => response.json())
    .then(data => {
      wifiStatus.textContent = data.status;
      wifiSSID.textContent = data.ssid;
      ipAddress.textContent = data.ip;
    })
    .catch(error => {
      console.error('Error fetching Wi-Fi status:', error);
    });
}

updateWiFiStatus();
setInterval(updateWiFiStatus, 2000);
```

</td>
</tr>
</table>

<br>

### 8.4. Wi-Fi 자동 재연결 기능

<table>
<tr>
<td width="40%" valign="top">

외부 공유기와의 연결이 끊겼을 경우 일정 시간 간격으로 자동 재연결을 시도하기 위한 코드이다.

- millis()를 활용한 10초 간격 재연결 조건 설정

- 외부 공유기 연결 여부 확인

- 저장된 SSID의 존재 여부 확인

- WiFi.begin()을 활용한 재연결 요청

- 마지막 연결 시도 시간 갱신

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
if (millis() - lastWiFiAttempt >= 10000 &&
    !isWiFiConnected() && !sta_ssid.isEmpty()) {
  WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
  lastWiFiAttempt = millis();
}
```

</td>
</tr>
</table>

<br>

---

## 9. EEPROM 기반 Wi-Fi 연결 정보 관리

### 9.1. EEPROM 초기화 및 저장 영역 구성

<table>
<tr>
<td width="40%" valign="top">

ESP8266의 전원이 차단되어도 Wi-Fi 연결 정보를 유지하기 위해 EEPROM 저장 영역을 초기화하는 코드이다.

- EEPROM 라이브러리 사용

- 256Byte 저장 영역 초기화

- SSID 및 비밀번호의 저장 주소 구분

- 문자열 길이와 데이터를 분리하여 저장

</td>
<td width="60%" valign="top">

**EEPROM 저장 영역 구성**

| 저장 주소 | 크기 | 저장 데이터 |
| --- | --- | --- |
| 0 | 1Byte | SSID 문자열 길이 |
| 1~32 | 32Byte | SSID 문자열 |
| 33 | 1Byte | 비밀번호 문자열 길이 |
| 34~96 | 63Byte | 비밀번호 문자열 |
| 97~255 | 159Byte | 미사용 영역 |
| **전체** | **256Byte** | |

</td>
</tr>
</table>

```cpp
 // main.cpp (ESP8266)

// 헤더 파일 선언부
#include <EEPROM.h>

// setup() 내부
EEPROM.begin(256);
```

<br>

### 9.2. Wi-Fi 연결 정보 저장

<table>
<tr>
<td width="40%" valign="top">

외부 공유기의 SSID 및 비밀번호를 EEPROM에 저장하여 전원이 차단되어도 연결 정보를 유지하기 위한 코드이다.

- SSID 및 비밀번호의 최대 문자열 길이 검사

- 저장 영역 침범 방지

- 문자열 길이를 지정된 주소에 저장

- 반복문을 활용한 1Byte 단위 문자열 기록

- EEPROM.commit()을 통한 플래시 메모리 저장

- 저장 성공 여부에 따른 시리얼 메시지 출력

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
void saveWiFiSettings()
{
  if (sta_ssid.length() > 32 || sta_password.length() > 63) {
    Serial.println("SSID 또는 비밀번호의 최대 길이를 초과했습니다.");
    return;
  }

  EEPROM.write(0, sta_ssid.length());
  EEPROM.write(33, sta_password.length());

  for(int i = 0; i < sta_ssid.length(); i++) {
    EEPROM.write(i + 1, sta_ssid[i]);
  }

  for(int j = 0; j < sta_password.length(); j++) {
    EEPROM.write(j + 34, sta_password[j]);
  }

  if (EEPROM.commit()) {
    Serial.println("Wi-Fi 설정 정보가 EEPROM에 저장되었습니다.");
  } else {
    Serial.println("EEPROM 저장 실패");
  }
}
```

</td>
</tr>
</table>

<br>

### 9.3. Wi-Fi 연결 정보 복원

<table>
<tr>
<td width="40%" valign="top">

EEPROM에 저장된 외부 공유기의 SSID 및 비밀번호를 읽어 연결 정보를 복원하기 위한 코드이다.

- 저장된 SSID 및 비밀번호의 문자열 길이 확인

- 문자열 길이 검사를 통한 비정상 데이터 읽기 방지

- 기존 연결 정보 변수 초기화

- EEPROM.read()를 활용한 1Byte 단위 데이터 읽기

- 반복문을 활용한 SSID 및 비밀번호 문자열 복원

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
void loadWiFiSettings()
{
  int ssidLength = EEPROM.read(0);
  int passwordLength = EEPROM.read(33);

  if (ssidLength <= 0 || ssidLength > 32) {
    return;
  }
  else if (passwordLength > 63) {
    return;
  }

  sta_ssid = "";
  for (int l = 1; l <= ssidLength; l++) {
    sta_ssid += (char)EEPROM.read(l);
  }

  sta_password = "";
  for (int p = 34; p <= passwordLength + 33; p++) {
    sta_password += (char)EEPROM.read(p);
  }
}
```

</td>
</tr>
</table>

<br>

### 9.4. 저장 및 복원 기능 연동과 검증

**ESP8266 부팅 시 연결 정보 복원**

<table>
<tr>
<td width="40%" valign="top">

ESP8266 부팅 시 EEPROM에 저장된 Wi-Fi 연결 정보를 복원하고 외부 공유기에 자동으로 연결하기 위한 코드이다.

- EEPROM 저장 영역 초기화

- 저장된 SSID 및 비밀번호 복원

- 복원된 SSID의 존재 여부 확인

- Wi-Fi 연결 요청 활성화

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)
 // setup() 내부
EEPROM.begin(256);

loadWiFiSettings();

Serial.println("Loaded Wi-Fi settings from EEPROM: SSID = " + sta_ssid);

if(!sta_ssid.isEmpty()) {
  wifiConfigChanged = true;
}
```

</td>
</tr>
</table>

<br>

**Wi-Fi 연결 성공 후 연결 정보 저장**

<table>
<tr>
<td width="40%" valign="top">

외부 공유기 연결이 확인된 상태에서 새로운 Wi-Fi 연결 정보를 EEPROM에 저장하기 위한 코드이다.

- 새로운 연결 정보 수신 시 저장 대기 상태 활성화

- Wi-Fi 연결 여부 및 저장 대기 상태 확인

- saveWiFiSettings()를 활용한 연결 정보 저장

- 저장 대기 상태 초기화를 통한 반복 호출 방지

</td>
<td width="60%" valign="top">

```cpp
 // main.cpp (ESP8266)

 // 전역 변수 선언부
bool wifiSavePending = false;

 // handleWiFiSettings() 내부
wifiSavePending = true;

 // loop() 내부
if (isWiFiConnected() && wifiSavePending) {
  saveWiFiSettings();
  wifiSavePending = false;
}
```

</td>
</tr>
</table>

<br>

**저장 및 복원 기능 검증**

- 외부 공유기 연결 후 ESP8266 전원 차단 및 재인가

- 기존 Wi-Fi 연결 정보 복원 확인

- 별도의 연결 정보 입력 없이 외부 공유기 자동 연결 확인

- 웹페이지에서 Wi-Fi 연결 상태가 정상적으로 표시되는지 확인

<br>
<br>

---

<br>

# 시스템 개선 및 최종 구현


## 1. 하드웨어 및 통신 구조 변경

### 1.1. UART 통신 방식 변경

Arduino Uno와 ESP8266 간 직접 UART 통신이 정상적으로 이루어지지 않는 문제가 발생하여 오실로스코프를 이용해 UART 신호를 확인하였다.

ESP8266의 RX 핀을 연결한 상태에서 신호 전압은 약 3V로 유지되었으며, 데이터 전송 시 LOW 신호가 0V 부근까지 하강하지 않고 소폭 감소하는 현상을 확인하였다.

이러한 측정 결과를 바탕으로 ESP8266 RX 핀의 이상 가능성을 추정하였으며, PC 기반 시리얼 중계 방식으로 통신 구조를 변경하였다. 

<br>

### 1.2. 웹 서버 및 실시간 통신 방식 변경

기존 동기식 웹 서버 구조를 개선하여 HTTP 요청과 실시간 데이터 통신을 효율적으로 처리하기 위해 ESPAsyncWebServer 기반의 비동기식 웹 서버로 변경하였다.

또한 기존 SSE 방식은 서버에서 웹페이지로 데이터를 전송하는 단방향 통신 방식이므로, LED 제어 명령을 전송하기 위해 별도의 HTTP 요청이 필요하였다.

이를 개선하기 위해 WebSocket 방식으로 전환하여 온습도 데이터 수신과 LED 제어 명령 전송을 하나의 연결에서 양방향으로 처리하도록 구성하였다.

| 구분 | 변경 전 | 변경 후 |
| --- | --- | --- |
| 웹 서버 | ESP8266WebServer | ESPAsyncWebServer |
| 요청 처리 방식 | 동기식 | 비동기식 |
| 실시간 통신 | SSE | WebSocket |
| 통신 방향 | 단방향 | 양방향 |

**온습도 데이터 전달 과정**

```text
DHT22 → Arduino Uno → PC 시리얼 중계 → ESP8266 → WebSocket → 웹페이지
```

**LED 제어 명령 전달 과정**

```text
웹페이지 → WebSocket → ESP8266 → PC 시리얼 중계 → Arduino Uno → LED
```

Arduino Uno에서 LED 밝기 제어를 완료하면 실제 적용된 밝기값을 ESP8266을 통해 웹페이지로 반환한다.

<br>

---

## 2. 최종 하드웨어 및 시리얼 통신 구성

### 2.1. Arduino Uno 배선 구성

Arduino Uno에 DHT22 센서, LED 및 PL2303 USB UART Board를 연결하여 온습도 측정, LED 밝기 제어 및 시리얼 통신 회로를 구성하였다.

| Arduino Uno | 연결 대상 | 연결 방식 |
| --- | --- | --- |
| 5V | DHT22 VCC | 직접 연결 |
| D2 | DHT22 DATA | 직접 연결 |
| D9 | LED 양극 | 62Ω 저항 2개 직렬 연결 |
| D6 (TX) | PL2303 RXD | 직접 연결 |
| D7 (RX) | PL2303 TXD | 직접 연결 |
| GND | DHT22, LED, PL2303 | 공통 접지 |

- DHT22의 VCC와 DATA 사이에 10kΩ 풀업 저항 연결
- PL2303의 VCCIO 및 DHT22의 NC 핀은 연결하지 않음

<img src="images/아두이노_배선과_저항_회로.PNG" alt="Arduino Uno 최종 배선도" width="800">

### 2.2. ESP8266 배선 구성

ESP8266과 PL2303을 연결하여 PC와의 시리얼 통신 및 펌웨어 업로드가 가능하도록 구성하였다.

| ESP8266 | PL2303 |
| --- | --- |
| VCC | VCCIO (3.3V) |
| CH_EN | VCCIO (3.3V) |
| RX | TXD |
| TX | RXD |
| GND | GND |

- RST 핀을 활용한 리셋 버튼 구성
- GPIO0 핀을 활용한 펌웨어 업로드 모드 전환 구성

<img src="images/11.PNG" alt="ESP8266과 PL2303 배선도" width="800">

<br>

### 2.3. 최종 하드웨어 구성

<img src="images/최종하드웨어실제배선.jpg" alt="최종 하드웨어 실물 구성" width="600">

<a name="hardware-link"></a>

[상세 하드웨어 및 핀 구성](docs/hardware.md)

<br>

---

## 3. 코드 리팩토링 및 프로그램 구조

### 3.1. 기능별 코드 모듈화

기존 main.cpp에 집중되어 있던 ESP8266 코드를 기능별로 분리하여 코드의 가독성 및 유지보수성을 개선하였다.

| 헤더 파일 | 주요 기능 |
| --- | --- |
| system.h | 시스템 초기화 및 주요 처리 함수 선언 |
| device.h | 센서 및 LED 제어 관련 함수 선언 |
| wifi.h | Wi-Fi 관련 라이브러리 및 함수 선언 |

| 파일명 | 주요 기능 |
| --- | --- |
| main.cpp | 시스템 초기화 및 기능별 함수 호출 |
| uart.cpp | UART 통신 및 수신 데이터 처리 |
| sensor.cpp | 온습도 데이터 저장 및 관리 |
| led.cpp | LED 제어 명령 전송 및 밝기값 관리 |
| web_server.cpp | 웹 서버 및 HTTP API 관리 |
| websocket.cpp | WebSocket 기반 실시간 데이터 전송 |
| wifi.cpp | Wi-Fi 연결, AP 설정, 주변 Wi-Fi 탐색 및 EEPROM 관리 |

<br>

### 3.2. 시스템 초기화 및 반복 처리 구조

main.cpp에서는 각 모듈의 초기화 함수와 반복 처리 함수를 호출하도록 구성하였다.

```cpp
#include "system.h"
#include "wifi.h"

void setup() {
  uartInit();
  wifiInit();
  webInit();
}

void loop() {
  webUpdate();
  wifiUpdate();
  uartUpdate();
}
```

| 함수 | 주요 기능 |
| --- | --- |
| uartInit() | UART 통신 초기화 |
| wifiInit() | Wi-Fi 및 EEPROM 초기화 |
| webInit() | 웹 서버 및 LittleFS 초기화 |
| webUpdate() | WebSocket 연결 및 Wi-Fi 탐색 결과 관리 |
| wifiUpdate() | Wi-Fi 연결 및 STA/AP 설정 관리 |
| uartUpdate() | UART 데이터 수신 및 처리 |

<br>

<a name="architecture-link"></a>

[상세 시스템 구조 및 데이터 전달 과정](docs/architecture.md)

---

## 4. UART 통신 및 데이터 처리

### 4.1. UART 통신 규격

Arduino Uno와 ESP8266 간 전달하는 데이터의 종류를 구분하기 위해 메시지 접두어를 활용하였다.

| 메시지 형식 | 전송 방향 | 기능 |
| --- | --- | --- |
| TEMP:값 | Arduino → ESP8266 | 온도 데이터 전달 |
| HUM:값 | Arduino → ESP8266 | 습도 데이터 전달 |
| LED:값 | ESP8266 → Arduino | LED 밝기 제어 명령 |
| LED_OK:값 | Arduino → ESP8266 | 실제 적용된 LED 밝기값 반환 |

- 통신 속도: 9600bps
- 메시지 구분: 줄바꿈 문자(`\n`)
- 데이터 형식: 문자열 기반 통신

### 4.2. UART 데이터 수신 및 처리

수신 데이터를 문자 단위로 버퍼에 저장하고, 줄바꿈 문자가 수신되면 메시지의 접두어에 따라 데이터를 분류하여 처리하도록 구현하였다.

- 온습도 데이터 수신 및 저장
- LED 밝기 제어 명령 수신 및 PWM 적용
- 실제 적용된 LED 밝기값 반환
- 수신 버퍼의 길이 제한 및 초과 데이터 처리

<a name="uart-protocol-link"></a>

[UART 통신 규격 및 상세 코드 설명](docs/uart-protocol.md)

<br>

---

## 5. 비동기 웹 서버 및 네트워크 통신 구현

### 5.1. 비동기 웹 서버 구성

ESPAsyncWebServer 및 ESPAsyncTCP 라이브러리를 활용하여 비동기식 웹 서버를 구성하였다.

<img src="images/ESPAsyncWebServer.PNG" alt="ESPAsyncWebServer 라이브러리" width="700">

- LittleFS 기반 HTML, CSS 및 JavaScript 파일 제공
- HTTP 요청에 따른 데이터 조회 및 Wi-Fi 설정 처리
- WebSocket 기반 실시간 양방향 통신

<br>

### 5.2. HTTP API 구성

| 요청 방식 | 경로 | 주요 기능 |
| --- | --- | --- |
| GET | `/` | 메인 웹페이지 제공 |
| GET | `/temperature` | 초기 온습도 및 LED 데이터 조회 |
| GET | `/wifi_status` | 외부 Wi-Fi 연결 상태 조회 |
| POST | `/api/wifi` | 외부 Wi-Fi 연결 설정 |
| GET | `/ap_status` | 자체 AP 정보 조회 |
| POST | `/api/ap` | 자체 AP 설정 변경 |

<br>

### 5.3. WebSocket 기반 실시간 양방향 통신

웹페이지와 ESP8266 사이에 WebSocket 연결을 생성하여 온습도 데이터 전송, LED 제어 및 주변 Wi-Fi 탐색 요청을 처리하도록 구현하였다.

| 메시지 유형 | 전송 방향 | 기능 |
| --- | --- | --- |
| 온습도 및 LED JSON 데이터 | ESP8266 → 웹페이지 | 실시간 상태 갱신 |
| LED:값 | 웹페이지 → ESP8266 | LED 밝기 제어 |
| WIFI_SCAN | 웹페이지 → ESP8266 | 주변 Wi-Fi 탐색 요청 |
| Wi-Fi 탐색 결과 JSON | ESP8266 → 웹페이지 | 탐색 결과 표시 |

온습도 및 LED 데이터는 다음과 같은 JSON 형식으로 전송한다.

```json
{
  "temperature": 19.1,
  "humidity": 33.2,
  "ledValue": 207
}
```

<br>

### 5.4. 주변 Wi-Fi 탐색 기능

ESP8266의 비동기 Wi-Fi 탐색 기능을 활용하여 주변 Wi-Fi의 이름과 신호 세기를 확인하도록 구현하였다.

- 비동기 탐색을 통한 다른 기능의 실행 유지
- 탐색 중 중복 실행 방지
- 클라이언트 ID 기반 탐색 결과 개별 전송
- 연결 종료 시 클라이언트 ID 제거
- 탐색 완료 후 30초 동안 재탐색 제한
- 이전 탐색 결과 재사용 및 남은 대기 시간 안내

<br>

### 5.5. STA/AP 설정 및 EEPROM 정보 관리

ESP8266의 AP 및 STA 동시 동작 모드를 활용하여 외부 Wi-Fi 연결과 자체 AP 설정 기능을 구현하였다.

- 외부 Wi-Fi SSID 및 비밀번호 설정
- 외부 Wi-Fi 자동 재연결
- 자체 AP 이름 및 비밀번호 변경
- AP 설정 정보 적용 및 저장
- 재부팅 시 저장된 연결 정보 복원

STA 및 AP 설정 정보가 서로 덮어쓰이지 않도록 EEPROM 저장 주소를 분리하였다.

| 저장 정보 | STA 주소 | AP 주소 |
| --- | --- | --- |
| SSID 길이 | 0 | 97 |
| SSID | 1~32 | 98~129 |
| 비밀번호 길이 | 33 | 130 |
| 비밀번호 | 34~96 | 131~193 |

<a name="api-link"></a>

[HTTP API, WebSocket 및 Wi-Fi 관련 상세 코드 설명](docs/api.md)

<br>

---

## 6. 웹페이지 통합 및 디자인

### 6.1. 웹페이지 파일 구성

웹페이지를 HTML, CSS 및 JavaScript 파일로 분리하여 관리하도록 구성하였다.

| 파일명 | 주요 기능 |
| --- | --- |
| index.html | 웹페이지 구조 및 사용자 입력 요소 구성 |
| style.css | 화면 배치 및 디자인 |
| script.js | 사용자 이벤트 및 서버 통신 처리 |

### 6.2. 대시보드 구성

- 실시간 온도 및 습도 표시
- 실제 적용된 LED 밝기값 표시
- 슬라이더를 활용한 LED 밝기 조절
- 숫자 입력 및 증감 버튼을 활용한 밝기값 설정
- WebSocket을 활용한 LED 제어 명령 전송

### 6.3. Wi-Fi 설정 화면 구성

- 외부 Wi-Fi 설정과 자체 AP 설정 화면 분리
- 메뉴 버튼을 활용한 설정 화면 전환
- 선택된 버튼의 활성화 색상 변경
- 주변 Wi-Fi 탐색 결과 및 신호 세기 표시
- IP 주소 접기 및 펼치기 기능

<a name="web-ui-link"></a>

[웹페이지 구성 및 상세 코드 설명](docs/web-ui.md)


<br>

---

## 7. 시스템 통합 및 동작 검증

### 7.1. PC 기반 시리얼 중계 통신 검증

Arduino Uno와 ESP8266을 PC에 연결하고 시리얼 중계 프로그램을 활용하여 양방향 데이터 통신을 구성하였다.

- 각 장치의 COM 포트 지정
- 통신 속도 9600bps 설정
- 온습도 데이터 및 LED 제어 명령 전달 확인

<img src="images/온습도LED값만받기(중계기).PNG" alt="시리얼 중계 통신 검증" width="800">

<br>

### 7.2. 온습도 실시간 모니터링 검증

DHT22에서 측정한 온습도 데이터가 Arduino Uno와 ESP8266을 거쳐 웹페이지에 실시간으로 표시되는 것을 확인하였다.

<img src="images/온습도값만받기(웹).PNG" alt="온습도 모니터링 검증" width="800">

<br>

### 7.3. LED 밝기 제어 검증

웹페이지에서 LED 밝기값을 설정하고, 실제 LED 밝기 변화 및 적용된 밝기값의 화면 표시를 확인하였다.

<img src="images/온습도LED값만받기(웹).PNG" alt="LED 밝기 제어 화면" width="800">

| LED 설정값 31 | LED 설정값 207 |
| --- | --- |
| <img src="images/LED31값.jpg" width="250"> | <img src="images/LED207값.jpg" width="250"> |

<br>

### 7.4. WebSocket 통신 검증

브라우저 개발자 도구를 활용하여 WebSocket 기반 온습도 데이터 수신 및 LED 제어 명령 전송을 확인하였다.

<img src="images/웹소켓 검증.PNG" alt="WebSocket 양방향 통신 검증" width="800">

<br>

### 7.5. 외부 Wi-Fi 연결 검증

외부 Wi-Fi 연결 및 연결 상태 표시 기능의 동작을 확인하였다.

<img src="images/외부wifi연결확인.PNG" alt="외부 Wi-Fi 연결 확인" width="800">

<br>

### 7.6. 주변 Wi-Fi 탐색 검증

주변 Wi-Fi 탐색 요청 후 탐색된 SSID와 신호 세기가 웹페이지에 표시되는 것을 확인하였다.

<img src="images/wifi부분_전체_웹.PNG" alt="주변 Wi-Fi 탐색 결과" width="800">

<br>

### 7.7. 자체 AP 설정 검증

웹페이지를 통해 ESP8266의 자체 AP 설정 정보를 변경하고, 변경된 AP 이름이 정상적으로 표시되는 것을 확인하였다.

<img src="images/자체ap수정웹화면.PNG" alt="자체 AP 설정 검증" width="800">

<br>

---

## 프로젝트 디렉터리 및 빌드

이 저장소는 두 개의 독립적인 PlatformIO 프로젝트를 포함한다.

- `arduino/`: Arduino Uno 기반 센서 측정, LED 제어 및 UART 통신
- `esp8266/`: ESP8266 기반 웹 서버, WebSocket, Wi-Fi 및 UART 통신
- `docs/`: 시스템 구조, 통신 규격 및 상세 개발 문서
- `images/`: 배선도, 실물 사진 및 동작 검증 이미지

### 프로그램 빌드

```powershell
pio run -d arduino
pio run -d esp8266
```

### 펌웨어 업로드

```powershell
pio run -d arduino -t upload
pio run -d esp8266 -t upload
```

### LittleFS 웹페이지 업로드

```powershell
pio run -d esp8266 -t uploadfs
```

펌웨어 업로드 전 실제 COM 포트를 확인하고 해당 포트를 사용 중인 시리얼 중계 프로그램을 종료한다.

<br>

---

## 프로젝트 결과 및 한계점

Arduino Uno와 ESP8266을 활용한 IoT 온습도 모니터링 시스템을 구현하고, 실시간 온습도 모니터링, LED 밝기 제어, 주변 Wi-Fi 탐색 및 STA/AP 설정 기능의 동작을 검증하였다.

Arduino Uno와 ESP8266 간 직접 UART 통신 문제로 인해 PC 기반 시리얼 중계 방식을 적용하였으며, 이로 인해 PC 없이 독립적으로 동작하기 어렵다는 한계가 있다.

최종적으로 주요 기능의 통합 및 동작 검증을 완료하며 프로젝트를 마무리하였다.

<br>

---

## 트러블슈팅

프로젝트 개발 과정에서 발생한 문제와 원인 분석 및 해결 과정을 별도의 문서로 정리하였다.

<a name="troubleshooting-link"></a>

[상세 트러블슈팅 기록](docs/troubleshooting.md)

<br>

---

## 개발 일지

<a name="development-log-link"></a>

[날짜별 개발 기록](docs/development-log.md)

