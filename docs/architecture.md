# 시스템 구조

Arduino Uno와 ESP8266 기반 모니터링 시스템의 전체 구성, 기능별 모듈 및 데이터 전달 구조에 관한 문서이다.

[README로 돌아가기](../README.md#architecture-link)

---

- **전체 시스템 구성**

```text
DHT22 ── Arduino Uno ── PC 시리얼 중계 ── ESP8266 ── 웹 브라우저
               │
              LED
```

| 구성 요소 | 주요 역할 |
| --- | --- |
| DHT22 | 온도 및 습도 측정 |
| Arduino Uno | 센서 데이터 수집 및 LED PWM 제어 |
| PC | 양방향 시리얼 데이터 중계 |
| ESP8266 | 웹 서버, WebSocket 및 Wi-Fi 기능 관리 |
| 웹 브라우저 | 실시간 데이터 확인 및 장치 제어 |

<br>

- **ESP8266 기능별 모듈 구성**

| 파일 | 주요 역할 |
| --- | --- |
| [main.cpp](../esp8266/src/main.cpp) | 전체 초기화 및 반복 처리 |
| [uart.cpp](../esp8266/src/uart.cpp) | UART 통신 및 수신 데이터 분류 |
| [sensor.cpp](../esp8266/src/sensor.cpp) | 온습도 데이터 저장 및 관리 |
| [led.cpp](../esp8266/src/led.cpp) | LED 제어 명령 전송 및 밝기값 관리 |
| [web_server.cpp](../esp8266/src/web_server.cpp) | HTTP API 및 WebSocket 이벤트 처리 |
| [websocket.cpp](../esp8266/src/websocket.cpp) | 실시간 데이터 전송 |
| [wifi.cpp](../esp8266/src/wifi.cpp) | STA/AP 설정, Wi-Fi 탐색 및 EEPROM 관리 |

<br>

- **온습도 데이터 전달 구조**

```text
DHT22 센서 측정
       ↓
Arduino Uno 데이터 전송
       ↓
PC 시리얼 중계
       ↓
uart.cpp
       ↓
sensor.cpp
       ↓
websocket.cpp
       ↓
웹페이지 데이터 갱신
```

<br>

- **LED 제어 및 적용값 반환 구조**

```text
웹페이지 LED 제어 요청
       ↓
web_server.cpp
       ↓
led.cpp
       ↓
PC 시리얼 중계
       ↓
Arduino Uno PWM 적용
       ↓
LED_OK 응답 및 PC 시리얼 중계
       ↓
uart.cpp
       ↓
led.cpp
       ↓
websocket.cpp
       ↓
웹페이지 실제 밝기값 갱신
```

<br>

- **Wi-Fi 설정 및 상태 관리 구조**

```text
웹페이지 STA/AP 설정 요청
       ↓
web_server.cpp
       ↓
wifi.cpp
       ↓
Wi-Fi 설정 적용
       ↓
EEPROM 저장
```

<br>

- **웹페이지 구성**

| 파일 | 주요 역할 |
| --- | --- |
| [index.html](../esp8266/data/index.html) | 화면 구조 및 사용자 입력 요소 구성 |
| [style.css](../esp8266/data/style.css) | 화면 디자인 및 배치 |
| [script.js](../esp8266/data/script.js) | 사용자 이벤트 및 서버 통신 처리 |

<br>

---

[README로 돌아가기](../README.md#architecture-link)