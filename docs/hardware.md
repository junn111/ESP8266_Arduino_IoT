# 하드웨어 및 배선 구성

최종 구현에 사용된 하드웨어, 핀 연결 및 시리얼 통신 회로 구성에 관한 문서이다.

[README로 돌아가기](../README.md#hardware-link)

---

- **사용 하드웨어**

| 부품 | 사용 목적 |
| --- | --- |
| Arduino Uno | 센서 측정 및 LED 제어 |
| ESP8266 ESP-01S | Wi-Fi 및 웹 서버 |
| DHT22 | 온습도 측정 |
| PL2303 USB UART Board | PC 시리얼 연결 |
| LED | PWM 밝기 제어 |
| 62Ω 저항 | LED 전류 제한 |
| 10kΩ 저항 | DHT22 풀업 저항 |
| 브레드보드 및 점퍼선 | 회로 구성 |

<br>

- **Arduino Uno 핀 구성**

| 핀 | 연결 대상 | 사용 목적 |
| --- | --- | --- |
| D2 | DHT22 DATA | 온습도 데이터 수신 |
| D6 | PL2303 RXD | SoftwareSerial TX |
| D7 | PL2303 TXD | SoftwareSerial RX |
| D9 | LED 양극 | PWM 밝기 제어 |
| 5V | DHT22 VCC | 센서 전원 공급 |
| GND | 공통 접지 | 회로 기준 전압 |

<img src="../images/아두이노_배선과_저항_회로.PNG" alt="Arduino Uno 배선도" width="800">

<br>

- **DHT22 및 LED 회로 구성**

  - DHT22 VCC와 DATA 사이에 10kΩ 풀업 저항 연결
  - DHT22 NC 핀 미연결
  - LED 양극과 Arduino D9 사이에 62Ω 저항 2개 직렬 연결
  - LED 음극 GND 연결

<br>

- **ESP8266 핀 구성**

| ESP8266 | 연결 대상 |
| --- | --- |
| VCC | PL2303 VCCIO (3.3V) |
| CH_EN | PL2303 VCCIO (3.3V) |
| RX | PL2303 TXD |
| TX | PL2303 RXD |
| GND | PL2303 GND |
| RST | 리셋 버튼 |
| GPIO0 | 펌웨어 업로드 모드 전환용 배선 |

<img src="../images/11.PNG" alt="ESP8266 배선도" width="800">

<br>

- **최종 통신 구성**

  - Arduino Uno와 ESP8266을 각각 PC에 연결
  - 시리얼 통신 속도 9600bps 사용
  - PC 기반 시리얼 중계 프로그램을 활용한 양방향 통신
  - Arduino Uno와 ESP8266 간 직접 TX/RX 연결 미사용
  - Arduino Uno 측 PL2303의 VCCIO 핀 미연결
  - Arduino Uno와 ESP8266의 GND를 서로 연결하여 공통 접지 구성

<br>

- **최종 하드웨어 실물**

<img src="../images/최종하드웨어실제배선.jpg" alt="최종 하드웨어 실물 구성" width="600">

<br>

---

[README로 돌아가기](../README.md#hardware-link)