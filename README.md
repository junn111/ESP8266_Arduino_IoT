# Arduino 및 ESP8266 기반 IoT 온습도 모니터링 시스템

## 프로젝트 개요

Arduino Uno와 DHT22 센서를 이용하여 실내 온도와 습도를 측정하고,
ESP8266을 통해 웹페이지에서 측정값을 실시간으로 확인하는 IoT 시스템 개발 프로젝트입니다.

웹페이지에서 LED 밝기를 조절하는 기능도 구현할 예정입니다.

사용 언어: C++, HTML, CSS, JavaScript (예정)

진행 기간: 2026.11.09 ~ 진행 중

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

---

## 10. 웹페이지 통합 및 디자인

### 10.1. 대시보드 및 Wi-Fi 설정 페이지 통합

<br>

### 10.2. 메뉴 버튼을 활용한 탭 전환

<br>

### 10.3. HTML과 JavaScript 파일 분리

<br>

### 10.4. CSS 기반 웹페이지 디자인


---

## 11. Arduino와 ESP8266 간 UART 통신

### 11.1. Arduino와 ESP8266 간 UART 배선 연결

기존 ESP8266과 PL2303의 배선 구성을 재활용하여 Arduino Uno와 ESP8266 간 UART 통신 회로를 구성하였다.

<table>
<tr>
<td width="50%" valign="top">

**기존 배선 변경**

- PL2303과 ESP8266 사이의 TX 및 RX 연결선 제거

- PL2303을 통한 ESP8266의 3.3V 전원 공급 유지

- 기존 리셋 버튼 및 펌웨어 업로드용 배선 유지

- Arduino Uno와 ESP8266의 GND를 연결하여 공통 접지 구성

</td>
<td width="50%" valign="top">

**Arduino Uno와 ESP8266 간 UART 배선 구성**

| Arduino Uno | ESP8266 | 연결 방식 |
| --- | --- | --- |
| D6 (TX) | RX | 전압 분배 회로를 거쳐 연결 |
| D7 (RX) | TX | 직접 연결 |
| GND | GND | 직접 연결 |

</td>
</tr>
</table>

<br>
**전압 분배 회로 구성**

Arduino Uno의 5V 출력 신호를 ESP8266의 RX 핀에 직접 전달하지 않도록 저항을 활용한 전압 분배 회로를 구성하였다.

- Arduino Uno D6과 ESP8266 RX 사이에 10kΩ 저항 2개를 직렬 연결

- ESP8266 RX와 Arduino Uno GND 사이에 10kΩ 저항 연결

- ESP8266 TX의 3.3V 출력 신호는 Arduino Uno D7에 직접 연결

<img src="images/18.PNG" alt="Arduino와 ESP8266 간 UART 통신" width="600">


<br>

### 11.2. SoftwareSerial 기반 UART 통신 설정

<table>
<tr>
<td width="40%" valign="top">

Arduino Uno의 PC 시리얼 통신과 ESP8266 간 UART 통신을 분리하기 위한 코드이다.

- SoftwareSerial 라이브러리 사용

- Arduino D6을 TX, D7을 RX 핀으로 지정

- mySerial 객체를 생성하여 별도의 시리얼 통신 구성

- 두 시리얼 통신의 통신 속도를 9600bps로 설정

</td>
<td width="60%" valign="top">

```cpp
// main.cpp (Arduino)

// 헤더 파일 선언부
#include <SoftwareSerial.h>

// 전역 변수 선언부
const int TX_PIN = 6; // 아두이노 TX
const int RX_PIN = 7; // 아두이노 RX
SoftwareSerial mySerial(RX_PIN, TX_PIN); // 소프트웨어 시리얼 객체 생성

// setup() 내부
Serial.begin(9600);
mySerial.begin(9600);
```

</td>
</tr>
</table>

<br>


---

## 12. 시스템 통합 및 동작 검증



---

## 프로젝트 디렉터리 및 빌드

이 저장소는 두 개의 독립적인 PlatformIO 프로젝트를 포함합니다.

- `arduino/`: 기존 Arduino Uno 소스, DHT22 센서, LED PWM 코드
- `esp8266/`: ESP-01S용 PlatformIO 기본 프로젝트 (웹 서버 및 UART 기능 미구현)
- `docs/troubleshooting.md`: 기존 문제 해결 기록
- `images/`: 기존 README와 문서에 사용된 이미지

VSCode에서 `arduino/` 또는 `esp8266/` 폴더를 각각 열어 빌드·업로드합니다.
또는 터미널에서 `pio run -d arduino`, `pio run -d esp8266` 명령을 사용합니다.

> 현재 Arduino 소스는 DHT22를 사용하며, 과제 명세서의 DHT11 및 UART 프로토콜은 아직 구현되지 않았습니다.
> ESP8266의 보드 설정(`esp01_1m`)은 실제 ESP-01S 모듈 사양을 확인하세요.
