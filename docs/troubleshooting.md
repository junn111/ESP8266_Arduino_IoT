# Arduino 및 ESP8266 기반 IoT 온습도 모니터링 시스템 트러블슈팅

## 프로젝트 개요

Arduino Uno와 DHT22 센서를 이용하여 실내 온도와 습도를 측정하고, ESP8266을 통해 웹페이지에서 측정값을 실시간으로 확인하는 IoT 시스템 개발 프로젝트입니다.

웹페이지에서 LED 밝기를 조절하고 ESP8266의 외부 Wi-Fi 연결 및 자체 AP 설정을 관리하는 기능도 구현하였습니다.

- 사용 언어: C++, HTML, CSS, JavaScript
- 진행 기간: 2026.11.09 ~ 2026.12.24

[README로 돌아가기](../README.md#troubleshooting-link)

---

## 온습도 센서 및 LED 제어 기능 챕터 트러블슈팅

### 1. DHT22 풀업 저항의 연결 방식 이해

**현상**
- DHT22 센서 회로 구성 과정에서 풀업 저항을 서로 다른 배선 사이에 연결하는 방법을 알지 못함.
- 풀업·풀다운 저항의 개념은 알고 있었으나 실제 회로에 적용하는 배선 방식에 대한 이해가 부족했음.

**환경**
- Arduino Uno
- DHT22 온습도 센서
- Wokwi 회로 시뮬레이터

**원인 가설**
- 전자회로 및 센서 배선 경험 부족으로 풀업 저항의 실제 연결 구조를 이해하지 못함.

**분석 과정**
- DHT22의 VCC, DATA, GND 핀 구성 확인.
- 풀업 저항의 연결 위치와 회로 구성 방식 검토.
- VCC와 DATA 사이에 저항을 연결하는 방식 학습.

**수정**
- 풀업 저항을 VCC와 DATA 사이에 연결하는 방식으로 배선 구조에 대한 이해 수정.
- 데이터 신호선의 논리 상태를 안정적으로 유지하기 위한 연결 원리 확인.

<img src="../images/a1.PNG" alt="DHT22 센서의 풀업 저항 연결 위치 및 배선 구조" width="400">

**검증**
- DHT22의 풀업 저항 연결 위치와 배선 원리를 확인함.
- 해당 학습 단계에서는 실제 회로에서 외부 풀업 저항을 추가한 동작 검증은 수행하지 않음.

**배운 점**
- 풀업 저항은 전원과 데이터 신호선 사이에 연결하여 신호의 기본 상태를 HIGH로 유지함.
- 회로 구성 시 부품 간 연결뿐 아니라 전원선과 신호선 사이의 연결 관계도 고려해야 함.

---

### 2. DHT22 센서 측정 코드의 `delay()` 사용으로 인한 다른 기능 실행 지연

**현상**
- DHT22 온습도 측정 코드를 먼저 구현한 후 LED 제어 기능을 추가하면서 실행 지연 문제가 발생함.
- 온습도 측정 간격을 위한 `delay()`가 다른 기능의 실행에도 영향을 줌.

기존 코드:

```cpp
// 센서 측정 간격
delay(2000);
```

**환경**
- Arduino Uno
- DHT22 온습도 센서
- LED 제어 기능
- VS Code 및 PlatformIO

**원인 가설**
- `delay()`가 지정된 시간 동안 프로그램의 다음 코드 실행을 지연시키기 때문으로 판단함.

**분석 과정**
- 기존 DHT22 온습도 측정 코드의 실행 구조 확인.
- `delay()`가 LED 제어 등 다른 기능의 실행에 미치는 영향 검토.
- `millis()`를 이용한 비차단 방식의 주기 제어 방법 학습.

**수정**
- 온습도 측정 간격에 사용하던 `delay()` 제거.
- `millis()`와 시간 저장 변수를 활용하여 약 2초 간격으로 온습도를 측정하도록 수정.
- 측정 실패 시 실행되던 `delay()`도 제거하고 오류 검사 코드는 유지함.

수정 코드 일부:

```cpp
if (millis() - time_a >= 2000) {
    time_a = millis();
```

**검증**
- 수정한 코드를 VS Code 및 PlatformIO 환경에서 업로드하여 LED 밝기 제어 기능의 동작을 확인함.
- 수정 전후의 응답 시간은 별도로 측정하지 않음.

**배운 점**
- `delay()`는 지정된 시간 동안 다른 코드의 실행도 지연시킬 수 있음.
- 여러 기능을 함께 처리하는 프로그램에서는 `millis()`를 활용한 비차단 방식의 시간 관리가 유용함.

---

### 3. `Serial.parseInt()`의 줄바꿈 문자로 인한 LED 밝기 제어 오류

**현상**
- 수신 데이터에서 정수를 추출하기 위해 사용한 `Serial.parseInt()`가 남아 있는 줄바꿈 문자로 인해 타임아웃 후 0을 반환하면서 LED가 꺼지는 문제 발생.

**환경**
- Arduino Uno
- LED 및 저항 회로
- 시리얼 통신 기반 LED 밝기 제어
- VS Code 및 PlatformIO

**원인 가설**
- `Serial.parseInt()`가 정수를 읽은 후 남은 줄바꿈 문자로 인해 다시 실행되면서 타임아웃 후 0을 반환하는 것으로 추정함.

**분석 과정**
- 시리얼 모니터에서 LED 밝기값을 입력한 후, 입력하지 않은 `0`이 추가로 출력되고 LED 밝기값이 0으로 변경되어 LED가 꺼지는 현상 확인.
- `Serial.parseInt()`가 정수를 읽은 뒤 남은 줄바꿈 문자로 인해 다시 실행되며, 타임아웃 후 `0`을 반환하는 원인 파악.
- 줄바꿈 설정을 해제하면 숫자의 끝을 구분할 문자가 없어 추가 입력을 기다리다가 기본 약 1초 후 정수를 반환한다는 점 확인.
- 입력 지연을 방지하기 위해 줄바꿈 설정을 유지하고, `Serial.peek()`와 `Serial.read()`로 남은 줄바꿈 문자를 제거하는 방법 검토.

**수정**
- 시리얼 모니터의 줄바꿈 설정을 유지하여 정수 입력 시 발생할 수 있는 타임아웃 지연을 방지함.
- `Serial.peek()`로 수신 버퍼의 다음 문자가 줄바꿈 문자(`\n`, `\r`)인지 확인하고, `Serial.read()`로 해당 문자를 제거하도록 수정함.
- 줄바꿈 문자가 아닌 경우에만 `Serial.parseInt()`를 실행하여 불필요한 0 반환으로 LED 밝기값이 변경되는 문제를 방지함.

수정 코드:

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

**검증**
- 수정 후 시리얼 모니터에서 밝기값 입력 시 불필요한 0 출력이 발생하지 않는지 확인.
- 입력한 밝기값이 LED에 정상적으로 적용되고 유지되는지 확인.

**배운 점**
- `Serial.parseInt()`는 숫자를 찾지 못하면 타임아웃 후 0을 반환할 수 있음을 학습.
- 줄바꿈 문자의 처리 방식에 따라 입력 오류와 응답 지연이 발생할 수 있음을 이해.
- `Serial.peek()`와 `Serial.read()`를 활용한 수신 버퍼 처리 방법 학습.

---

## ESP8266 챕터 트러블슈팅

### 1. Arduino Uno와 ESP8266 간 직접 UART 통신 오류

**현상**
- Arduino Uno와 ESP8266 간 직접 UART 통신 회로를 구성하였으나 데이터 통신이 정상적으로 이루어지지 않는 문제가 발생함.

**환경**
- Arduino Uno
- ESP8266 ESP-01S
- PL2303 USB UART Board
- 전압 분배 회로
- 오실로스코프
- VS Code 및 PlatformIO

**원인 가설**
- UART 신호 측정 결과를 바탕으로 ESP8266 RX 핀의 이상 가능성을 추정함.

**분석 과정**
- Arduino Uno와 ESP8266 간 TX/RX 배선 및 공통 접지 구성 확인.
- Arduino Uno의 5V 출력 신호를 ESP8266의 RX 핀에 전달하기 위한 전압 분배 회로 구성 확인.
- 오실로스코프를 활용하여 UART 데이터 전송 시 신호 전압의 변화 확인.
- ESP8266의 RX 핀을 연결한 상태에서 신호 전압이 약 3V로 유지되는 것을 확인함.
- 데이터 전송 시 LOW 신호가 0V 부근까지 하강해야 하지만 전압이 소폭 감소하는 현상만 발생함.
- 이러한 측정 결과를 바탕으로 ESP8266 RX 핀의 이상 가능성을 추정하였으나 실제 고장 여부는 확정하지 못함.

**기존 UART 통신 회로**

<img src="../images/18.PNG" alt="Arduino Uno와 ESP8266 간 직접 UART 통신 회로" width="800">

**수정**
- ESP8266 RX 핀의 이상 가능성을 고려하여 Arduino Uno와 ESP8266 간 직접 UART 통신 방식을 변경함.
- 각 장치의 시리얼 통신을 PC에 연결하는 구조로 변경함.
- PC 기반 시리얼 중계 프로그램을 활용하여 Arduino Uno와 ESP8266 간 양방향 데이터 통신을 구성함.
- 직접 TX/RX 연결 대신 PC를 경유하여 온습도 데이터 및 LED 제어 명령을 전달하도록 구성함.

**변경 전 통신 구조**

```text
Arduino Uno ↔ ESP8266
```

**변경 후 통신 구조**

```text
Arduino Uno ↔ PC 시리얼 중계 ↔ ESP8266
```

**검증**
- Arduino Uno에서 전송한 온습도 데이터가 PC 시리얼 중계를 통해 ESP8266에 정상적으로 전달되는 것을 확인함.
- ESP8266에서 전송한 LED 제어 명령이 Arduino Uno에 전달되고 실제 LED 밝기가 변경되는 것을 확인함.
- Arduino Uno에서 반환한 LED 밝기값이 ESP8266을 통해 웹페이지에 정상적으로 표시되는 것을 확인함.

**배운 점**
- UART 통신 오류 발생 시 소프트웨어뿐 아니라 실제 회로의 신호 전압 및 파형도 확인해야 함.
- 오실로스코프를 활용하여 디지털 통신 신호의 HIGH 및 LOW 상태를 확인하는 방법을 학습함.
- 신호 측정 결과를 활용하여 하드웨어 이상 가능성을 추정할 수 있음을 이해함.
- 직접 통신이 어려운 경우 시리얼 중계를 활용한 대체 통신 구조를 구성할 수 있음을 학습함.

---

### 2. 동기식 웹 서버 및 SSE 기반 통신 구조의 개선

**현상**
- 기존 SSE 기반 통신 구조에서는 ESP8266에서 웹페이지로 데이터를 실시간 전송할 수 있으나, 웹페이지에서 LED 제어 명령을 전송하려면 별도의 HTTP 요청이 필요함.
- 온습도 데이터 전송과 LED 제어 명령 처리가 서로 다른 통신 방식으로 구성되어 있었음.

**환경**
- ESP8266 ESP-01S
- ESP8266WebServer
- Server-Sent Events(SSE)
- HTML 및 JavaScript

**원인 가설**
- SSE가 서버에서 클라이언트로 데이터를 전달하는 단방향 통신 방식이기 때문에 별도의 제어 요청 처리가 필요한 것으로 판단함.

**분석 과정**
- 기존 동기식 웹 서버의 HTTP 요청 처리 구조 검토.
- SSE 기반 실시간 데이터 전송과 HTTP 기반 LED 제어 명령의 전달 구조 확인.
- 비동기식 웹 서버 및 WebSocket 기반 양방향 통신 방식 검토.

**수정**
- ESP8266WebServer 기반 동기식 웹 서버를 ESPAsyncWebServer 기반 비동기식 웹 서버로 변경함.
- SSE로 처리하던 실시간 데이터 전송을 WebSocket 방식으로 변경함.
- 웹페이지의 LED 제어 명령도 WebSocket을 통해 전송하도록 수정함.
- 주변 Wi-Fi 탐색 요청 및 탐색 결과 전송에도 WebSocket을 활용하도록 구성함.

| 구분 | 변경 전 | 변경 후 |
| --- | --- | --- |
| 웹 서버 | ESP8266WebServer | ESPAsyncWebServer |
| 요청 처리 방식 | 동기식 | 비동기식 |
| 실시간 통신 | SSE | WebSocket |
| 실시간 통신 방향 | 단방향 | 양방향 |

**검증**
- WebSocket 연결을 통한 온습도 및 LED 밝기 데이터 수신 확인.
- 웹페이지에서 WebSocket으로 전송한 LED 제어 명령의 정상적인 처리 확인.
- 브라우저 개발자 도구를 활용하여 WebSocket 송수신 메시지 확인.

**배운 점**
- SSE와 WebSocket의 통신 구조 및 통신 방향의 차이를 이해함.
- 양방향 데이터 통신이 필요한 시스템에서는 WebSocket을 활용할 수 있음을 학습함.
- 시스템의 기능과 통신 요구사항에 따라 적합한 웹 서버 및 데이터 전송 방식을 선택해야 함을 이해함.

---

## 브라우저 HTML 챕터 트러블슈팅

### 1. LED 밝기 입력값 범위 제한 및 화면 표시 불일치

**현상**
- LED 밝기 숫자 입력칸에 0~255 범위를 벗어난 값을 입력하고 설정 버튼을 누르면, 입력값은 정상 범위로 보정되지만 화면의 LED 밝기 표시값은 변경되지 않는 문제 발생.
- 예를 들어 `300`을 입력하고 설정 버튼을 누르면 숫자 입력칸은 `255`로 변경되지만, LED 밝기 표시값에는 `300`이 그대로 표시됨.
- 설정 버튼을 두 번 눌러야 LED 밝기 표시값이 정상 범위로 변경되는 현상 확인.

<img src="../images/a2.PNG" alt="LED 밝기 입력값 300이 255로 보정되었지만 현재 LED 밝기 표시값은 300으로 유지되는 현상" width="400">

**환경**
- ESP8266(ESP-01S) 기반 IoT 온습도 모니터링 웹페이지
- HTML 및 JavaScript를 이용한 LED 밝기 제어 인터페이스
- LED 밝기 조절 슬라이더(`ledSlider`)
- 숫자 입력칸(`ledInput`) 및 설정 버튼(`ledButton`)
- LED 밝기 표시 요소(`ledValue`)
- VS Code 및 PlatformIO

**원인 가설**
- LED 밝기 입력값을 검사하는 조건문의 실행 위치가 잘못되어 화면 표시값과 실제 보정된 입력값이 일치하지 않는 것으로 추정.
- HTML의 숫자 입력칸에 `min="0"`, `max="255"`를 지정했지만, JavaScript에서 해당 범위를 벗어난 입력값을 화면에 먼저 반영하는 것이 원인일 가능성 검토.

**분석 과정**

1. LED 밝기 입력 및 표시 구조 확인

```html
<p>LED 밝기: <span id="ledValue">0</span></p>
<input type="range" id="ledSlider" min="0" max="255" value="0">
<input type="number" id="ledInput" min="0" max="255" value="0">
<button id="ledButton">LED 밝기 설정</button>
```

- `ledValue`: 현재 LED 밝기값 표시.
- `ledSlider`: 0~255 범위의 밝기 조절.
- `ledInput`: 밝기값 직접 입력.
- `ledButton`: 입력값 적용 버튼.
- 숫자 입력칸의 `min`, `max` 속성은 범위 정보를 지정하지만, JavaScript에서 값을 읽고 사용하는 순서까지 자동으로 제어하지는 않음.

2. 문제가 발생한 JavaScript 코드 확인

```javascript
ledButton.addEventListener('click', function() {
    ledValue.textContent = ledInput.value;
    ledSlider.value = ledInput.value;

    if (ledInput.value < 0) {
        ledInput.value = 0;
    } else if (ledInput.value > 255) {
        ledInput.value = 255;
    }

    fetch('/led?value=' + ledInput.value)
        .then(response => response.text())
        .then(data => {
            console.log(data);
        });
});
```

- `ledValue.textContent`에서 범위 검사 이전의 입력값을 화면에 표시함.
- `ledSlider.value`에서 입력값을 슬라이더에 적용함.
- 이후 `if ~ else if` 조건문에서 입력값을 0~255 범위로 보정함.
- `fetch()`는 보정된 `ledInput.value`를 ESP8266으로 전송하도록 작성되어 있음.

3. 입력값 `300`을 기준으로 실행 순서 분석

| 실행 순서 | 처리 내용 | 결과 |
|---|---|---|
| 1 | 숫자 입력 | `300` |
| 2 | LED 밝기 표시 | `300` |
| 3 | 슬라이더 값 설정 | 최댓값 `255`로 제한 |
| 4 | 입력값 범위 검사 | `300 → 255` |
| 5 | ESP8266 전송 요청 | `255` |
| 6 | 설정 버튼 재클릭 | 표시값 `255` |

- 슬라이더는 자체 범위 제한에 따라 최댓값으로 설정되지만, `ledValue`는 일반 텍스트 표시 요소이므로 입력값 `300`이 그대로 출력됨.
- 첫 번째 클릭에서 입력값이 `255`로 보정되기 때문에 두 번째 클릭에서는 정상적인 값이 표시됨.
- 이를 통해 입력값 보정 자체가 아니라 **입력값을 검사하는 코드의 실행 순서**가 문제임을 확인함.

**수정**

- 입력값 범위 검사 조건문을 버튼 클릭 이벤트 리스너의 가장 위로 이동.
- 입력값을 보정한 이후 ESP8266 전송 요청, 슬라이더 변경, LED 밝기 표시 순서로 코드 배치.
- 기존 기능과 조건문은 유지하고 코드 실행 순서만 변경.

수정 후 `index.html` 코드:

```javascript
ledButton.addEventListener('click', function() { // LED 밝기 설정 버튼 클릭 시 실행되는 이벤트 리스너

    if (ledInput.value < 0) { // 입력 값이 0보다 작은 경우
        ledInput.value = 0; // 입력 값을 0으로 설정
    } else if (ledInput.value > 255) { // 입력 값이 255보다 큰 경우
        ledInput.value = 255; // 입력 값을 255로 설정
    }

    fetch('/led?value=' + ledInput.value) // LED 밝기 값을 ESP8266로 전송
        .then(response => response.text()) // 응답을 텍스트로 변환
        .then(data => { // 응답 데이터를 콘솔에 출력
            console.log(data); // 서버에서 반환된 메시지를 콘솔에 출력
        });

    ledSlider.value = ledInput.value; // 슬라이더 값을 입력 값으로 설정
    ledValue.textContent = ledInput.value; // LED 밝기 값을 표시
});
```

수정 후 실행 순서:

1. 입력값이 0 미만이면 0으로 보정.
2. 입력값이 255 초과이면 255로 보정.
3. 보정된 값을 ESP8266으로 전송 요청.
4. 슬라이더에 보정된 값 적용.
5. 현재 LED 밝기 표시값 변경.

**검증**

수정 전 확인된 현상:
- `300` 입력 시 첫 번째 클릭에서 LED 밝기 표시값이 `300`으로 유지됨.
- 두 번째 클릭에서 표시값이 `255`로 변경됨.

당시 수정 후 확인할 항목:

| 입력값 | 기대 표시값 | 기대 전송값 |
|---|---|---|
| `-10` | `0` | `0` |
| `0` | `0` | `0` |
| `128` | `128` | `128` |
| `255` | `255` | `255` |
| `300` | `255` | `255` |

- 각 입력값에 대해 설정 버튼을 한 번만 눌러도 숫자 입력칸, 슬라이더, LED 밝기 표시값이 일치하는지 확인 필요.
- 브라우저 개발자 도구를 통해 ESP8266으로 전송하는 요청값 확인 필요.
- 실제 LED 밝기 변경 동작은 하드웨어 연결 후 별도 검증 필요.

이후 최종 구현에서는 WebSocket을 통해 LED 제어 명령을 전송하고, Arduino Uno에서 반환한 실제 적용 밝기값을 웹페이지에 표시하는 방식으로 변경함.

**배운 점**
- JavaScript는 코드 작성 순서에 따라 실행되므로 동일한 조건문이라도 배치 위치에 따라 결과가 달라질 수 있음을 이해함.
- HTML의 `min`, `max` 속성만으로 JavaScript에서 사용하는 입력값이 자동 보정되는 것은 아님을 학습함.
- 사용자 입력값은 화면 표시 및 서버 전송 전에 검사하고 보정해야 함을 이해함.
- 숫자 입력칸, 슬라이더, 화면 표시 요소가 동일한 보정값을 사용하도록 처리 순서를 구성하는 것이 중요함을 학습함.

---

### 2. STA/AP 설정 화면 전환 및 버튼 활성화 상태 변경 오류

**현상**
- 외부 Wi-Fi 설정 및 자체 AP 설정 버튼을 구현하는 과정에서 화면 전환이 정상적으로 이루어지지 않는 문제가 발생함.
- STA/AP 설정 버튼을 클릭해도 활성화된 버튼의 색상이 변경되지 않는 현상 발생.
- 자체 AP 설정 화면에서도 주변 Wi-Fi 탐색 영역이 표시되는 현상 발생.

**환경**
- ESP8266 기반 IoT 온습도 모니터링 웹페이지
- HTML, CSS 및 JavaScript
- STA/AP 설정 화면 전환 버튼

**원인 가설**
- HTML 요소의 배치 구조 및 JavaScript에서 참조하는 요소의 ID가 일치하지 않아 화면 전환과 버튼 활성화 상태 변경에 문제가 발생하는 것으로 판단함.

**분석 과정**
- STA 설정 영역과 AP 설정 영역의 div 태그 배치 구조 확인.
- STA 설정 영역 내부에 AP 설정 영역이 포함되어 있는 구조 확인.
- STA 설정 영역을 숨기면 내부에 배치된 AP 설정 영역도 함께 숨겨질 수 있음을 확인함.
- JavaScript의 `hidden` 속성을 활용한 화면 전환 방식 확인.
- JavaScript에서 `wifiScanArea` ID를 참조하고 있으나 HTML의 주변 Wi-Fi 탐색 영역에는 해당 ID가 지정되어 있지 않음을 확인함.
- 존재하지 않는 HTML 요소의 `hidden` 속성에 접근하면 오류가 발생하여 이후 코드 실행이 중단될 수 있음을 확인함.
- HTML 문서의 div 태그 구조를 확인하는 과정에서 불필요한 닫는 태그도 발견함.

**수정**
- STA 설정 영역과 AP 설정 영역을 독립적으로 배치함.
- `classList.add()`와 `classList.remove()`를 활용하여 선택된 버튼의 활성화 상태를 변경하도록 구성함.
- 버튼 활성화 상태 변경 코드를 화면 전환 처리 이전에 배치함.
- 주변 Wi-Fi 탐색 영역에 JavaScript에서 사용하는 ID를 지정함.
- 불필요한 div 닫는 태그를 제거함.

기존 HTML 코드:

```html
<div class="wifiControl">
```

수정 HTML 코드:

```html
<div class="wifiControl" id="wifiScanArea">
```

STA/AP 화면 전환 코드:

```javascript
// STA/AP 설정 화면 전환
const staButton = document.getElementById('staButton');
const apButton = document.getElementById('apButton');

// 외부 WiFi 설정 버튼
staButton.addEventListener('click', function() { // 대시보드 버튼 클릭 시 실행되는 이벤트 리스너

    staButton.classList.add('active');
    apButton.classList.remove('active');

    document.getElementById('staSettings').hidden = false; // 
    document.getElementById('apSettings').hidden = true; // 
    document.getElementById('wifiScanArea').hidden = false; // 

});

// 자체  AP 설정 버튼
apButton.addEventListener('click', function() { // 대시보드 버튼 클릭 시 실행되는 이벤트 리스너

    apButton.classList.add('active');
    staButton.classList.remove('active');

    document.getElementById('staSettings').hidden = true; // 
    document.getElementById('apSettings').hidden = false; // 
    document.getElementById('wifiScanArea').hidden = true; // 

});
```

**검증**
- 외부 Wi-Fi 설정 및 자체 AP 설정 버튼 클릭 시 설정 화면이 전환되는 것을 확인함.
- 선택된 버튼의 활성화 색상이 정상적으로 변경되는 것을 확인함.
- 주변 Wi-Fi 탐색 영역의 ID와 JavaScript에서 참조하는 ID가 일치하도록 수정함.

**배운 점**
- HTML의 부모 요소와 자식 요소 관계에 따라 화면 표시 여부가 달라질 수 있음을 이해함.
- JavaScript에서 HTML 요소를 참조할 때 ID가 정확하게 일치해야 함을 학습함.
- 이벤트 처리 과정에서 발생한 오류가 이후 코드 실행에 영향을 줄 수 있음을 이해함.
- HTML 태그의 시작과 종료 구조를 정확하게 관리해야 함을 학습함.

<br>

---

[README로 돌아가기](../README.md#troubleshooting-link)