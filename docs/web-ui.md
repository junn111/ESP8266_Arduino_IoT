# 웹페이지 구성 및 사용자 인터페이스 구현

ESP8266에서 제공하는 웹페이지의 화면 구성, CSS 디자인, JavaScript 이벤트 처리 및 서버 통신에 관한 문서이다.

[README로 돌아가기](../README.md#web-ui-link)

| 대시보드 | 외부 Wi-Fi 설정 | 자체 AP 설정 |
| --- | --- | --- |
| ![](<../images/온습도LED값만받기(웹).PNG>) | ![](../images/외부wifi연결확인.PNG) | ![](../images/자체ap수정웹화면.PNG) |

---

## HTML 기반 웹페이지 구성

- **문서 초기 설정 및 상단 메뉴**

  - 파일: `esp8266/data/index.html`
  - 위치: 1~19번째 줄
  - 문자 인코딩, 화면 크기 대응, JavaScript와 CSS 파일 연결 및 상단 메뉴 구성

```html
<!DOCTYPE html>

<html>
<head>
    <title>ESP8266 Temperature Monitor</title> <!-- 웹페이지 제목 설정 -->
    <meta charset="UTF-8"> <!-- 문자 인코딩 설정 -->
    <script defer src="script.js"></script> <!-- script.js 파일을 비동기적으로 로드 -->
    <meta name="viewport" content="width=device-width, initial-scale=1.0"> <!-- 모바일 화면 크기 대응 -->
    <link rel="stylesheet" href="style.css"> <!-- CSS 파일 연결 -->
</head>
<body>

    <h1>ESP8266 기반 모니터링 시스템</h1> <!-- 웹페이지 제목 -->

    <nav aria-label="메뉴">
    <button id="homeButton" class="active">대시보드</button> <!--대시보드 버튼 -->
    <button id="wifiButton">Wi-Fi 설정</button> <!-- Wi-Fi 설정 버튼 -->
    </nav>
```

<br>

- **대시보드 상태 표시**

  - 파일: `esp8266/data/index.html`
  - 위치: 20~28번째 줄
  - 온도, 습도 및 실제 LED 밝기값 표시 영역 구성

```html
    <main>
    <!-- 대시보드 -->
    <section id="home">
    <div class="monitor">
    <p>온도: <span id="temperature">--</span>°C</p> <!-- 온도 표시 -->
    <p>습도: <span id="humidity">--</span>%</p> <!-- 습도 표시 -->
    <p>LED : <span id="ledValue">0</span></p> <!-- 현재 LED 밝기 표시 -->
</div>
```

<br>

- **LED 밝기 제어 인터페이스**

  - 파일: `esp8266/data/index.html`
  - 위치: 29~44번째 줄
  - 슬라이더, 숫자 입력창, 증감 버튼 및 설정 버튼 구성

```html
<div class="ledControl">
    <input type="range" id="ledSlider" min="0" max="255" value="0"> <!-- LED 밝기 조절 슬라이더 -->

    <div class="ledButtons">
    <button id="led_Minus10Button">-10</button> <!-- LED 밝기 10 감소 버튼 -->
    <button id="led_Minus1Button">-1</button> <!-- LED 밝기 1 감소 버튼 -->
    <input type="number" id="ledInput" min="0" max="255" value="0"> <!-- LED 밝기 값을 입력할 수 있는 숫자 입력 필드 -->
    <button id="led_Plus1Button">+1</button> <!-- LED 밝기 1 증가 버튼 -->
    <button id="led_Plus10Button">+10</button> <!-- LED 밝기 10 증가 버튼 -->
    </div>

    <button id="ledButton">LED 설정 확인</button> <!-- LED 밝기 설정 버튼 -->
    </div>
    </section>
```

<br>

- **STA/AP 설정 하위 메뉴**

  - 파일: `esp8266/data/index.html`
  - 위치: 45~55번째 줄
  - 외부 Wi-Fi 설정 및 자체 AP 설정 메뉴 구성

```html
<!-- Wi-Fi 설정 -->
<section id="wifi" hidden>
    <div class="wifiSettingsBox">
    <h2>Wi-Fi 설정</h2>

    <!-- Wi-Fi 설정 하위 메뉴 -->
    <nav>
        <button type="button" id="staButton" class="active">외부 Wi-Fi 설정</button>
        <button type="button" id="apButton">자체 AP 설정</button>
    </nav>
```

<br>

- **외부 Wi-Fi 설정 및 상태 표시**

  - 파일: `esp8266/data/index.html`
  - 위치: 56~78번째 줄
  - SSID 및 비밀번호 입력 폼 구성
  - 외부 Wi-Fi 연결 상태 및 SSID 표시
  - details 요소를 활용한 IP 주소 접기 및 펼치기

```html
    <!-- STA 설정 -->
    <div id="staSettings">

        <form id="wifiForm">
            <label for="ssid">SSID:</label>
            <input type="text" id="ssid" name="ssid" required><br><br>

            <label for="password">Password:</label>
            <input type="password" id="password" name="password" required><br><br>

            <button type="submit">설정</button>
        </form>

        <p id="status"></p>
        <p>Wi-Fi 상태: <span id="wifiStatus">연결되지 않음</span></p>
        <p>연결된 Wi-Fi: <span id="wifiSSID">--</span></p>
        <details>
          <summary>IP 주소 보기</summary>
          <p><span id="ipAddress">--</span></p>
        </details>

        </div>
```

<br>

- **자체 AP 설정 및 상태 표시**

  - 파일: `esp8266/data/index.html`
  - 위치: 79~102번째 줄
  - 자체 AP 이름 및 비밀번호 입력 폼 구성
  - 현재 AP 이름 및 IP 주소 표시

```html
        <!-- AP 설정 -->
    <div id="apSettings" hidden>

        <form id="apForm">
            <label for="apSsid">AP 이름:</label>
            <input type="text" id="apSsid" name="ssid" required><br><br>

            <label for="apPassword">Password:</label>
            <input type="password" id="apPassword" name="password" required><br><br>

            <button type="submit">설정</button>
        </form>

        <p id="apStatus"></p>
        <p>현재 AP 이름: <span id="apSSID">--</span></p>
        <details>
          <summary>AP IP 주소 보기</summary>
          <p><span id="apIpAddress">--</span></p>
        </details>

    </div>

    </div>
```

<br>

- **주변 Wi-Fi 탐색 영역 및 문서 마무리**

  - 파일: `esp8266/data/index.html`
  - 위치: 103~117번째 줄
  - 탐색 버튼, 탐색 상태 및 결과 목록 구성
  - wifiScanArea ID를 활용한 탐색 영역 표시 여부 제어

```html
        <!-- 주변 Wi-Fi 탐색기 -->
        <div class="wifiControl" id="wifiScanArea">
            <div class="wifiScanHeader">
                <h3>주변 Wi-Fi 탐색기</h3>
                <button type="button" id="wifiScanButton">탐색</button>
            </div>

            <p id="wifiScanStatus"></p>
            <ul id="wifiScanList"></ul>
        </div>

</section>
</main>
</body>
</html>
```

<br>

---

## CSS 기반 웹페이지 디자인

- **페이지 기본 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 1~11번째 줄
  - 화면 너비, 최대 너비, 중앙 정렬 및 반응형 글자 크기 설정

```css
body {
    width: 90%;        /* 전체 화면 너비의 90% 사용 */
    max-width: 1200px; /* 최대 너비 제한 */
    margin: 0 auto;    /* 좌우 중앙 정렬 */
    font-size: clamp(16px, 2vw, 24px);     /* 기본 글자 크기 */
}

h1 {
    color: #000000;    /* 제목 글자 색상 */
}
```

<br>

- **상단 메뉴 버튼 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 12~34번째 줄
  - Flex 레이아웃을 활용한 메뉴 버튼 배치
  - 활성화된 메뉴 버튼의 배경색 변경

```css
nav {
    display: flex;      /* 플렉스 박스 사용 */
    gap: 4px;              /* 버튼 간격 */
    border-bottom: 2px solid #2d979b; /* 하단 테두리 */
    padding-bottom: 3px; /* 하단 여백 */

    #homeButton, #wifiButton {
        padding: 10px 20px;         /* 버튼 내부 여백 */
        background-color: #939393;     /* 버튼 배경색 */
        color: #FFFFFF;         /* 버튼 글자 색상 */
        flex: 1;                /* 버튼이 동일한 크기를 가지도록 설정 */
        margin: 0;         /* 버튼 간격 */
        border: none;            /* 버튼 테두리 제거 */
        border-radius: 5px 5px 0 0;        /* 버튼 모서리 둥글게 */
        font-size: inherit;          /* 버튼 글자 크기 상속 */
        cursor: pointer;           /* 마우스 커서 포인터로 변경 */
    }
}

#homeButton.active, #wifiButton.active {
    background-color: #1e6365; /* 활성화된 버튼 배경색 */
}
```

<br>

- **온습도 및 LED 상태 표시 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 35~52번째 줄
  - Grid 레이아웃을 활용한 3열 배치 및 측정값 강조

```css
.monitor {
    display: grid;                         /* 그리드 레이아웃 사용 */
    grid-template-columns: repeat(3, 1fr); /* 동일한 너비의 3열 배치 */
    gap: 10px;                            /* 항목 사이 간격 */
}

.monitor p {
    padding: 15px 5px;         /* 내부 여백 */
    background-color: #f5f5f5; /* 배경색 */
    border-radius: 5px;        /* 모서리 둥글게 */
    text-align: center;        /* 중앙 정렬 */
}

.monitor span {
    font-weight: bold;        /* 측정값 글자 굵게 */
    color: #2d8d78;           /* 측정값 글자 색상 */
}
```

<br>

- **LED 제어 영역 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 53~118번째 줄
  - 슬라이더 및 손잡이 디자인 구성
  - LED 제어 영역의 테두리 및 버튼 배치
  - 숫자 입력창 및 LED 설정 버튼 디자인

```css
#ledSlider {
    appearance: none;          /* 브라우저 기본 디자인 제거 */
    width: 100%;               /* 슬라이더 전체 너비 */
    height: 15px;              /* 슬라이더 막대 두께 */
    background-color: #cccccc; /* 슬라이더 막대 색상 */
    border-radius: 10px;       /* 막대 모서리 둥글게 */
    margin: 20px 0;            /* 위아래 여백 */
    cursor: pointer;           /* 마우스 커서 변경 */
}

.ledControl {
    border: 2px solid #939393; /* 전체 영역 테두리 */
    border-radius: 8px;        /* 테두리 모서리 둥글게 */
    padding: 15px;            /* 테두리 내부 여백 */
    margin-top: 10px;         /* 상단 여백 */
}

/* 슬라이더 손잡이 스타일 */
#ledSlider::-webkit-slider-thumb {
    appearance: none;          /* 기본 손잡이 디자인 제거 */
    width: 30px;               /* 손잡이 너비 */
    height: 30px;              /* 손잡이 높이 */
    background-color: #2d8d78; /* 손잡이 색상 */
    border-radius: 50%;        /* 원형 손잡이 */
    cursor: pointer;           /* 마우스 커서 변경 */
}

.ledButtons {
    display: flex; /* 내부 요소 가로 배치 */
    gap: 4px;      /* 요소 사이 간격 */

    #led_Minus1Button, #led_Minus10Button,
    #led_Plus1Button, #led_Plus10Button {
        padding: 10px 15px;         /* 버튼 내부 여백 */
        min-height: 50px;           /* 버튼 최소 높이 */
        background-color: #939393;  /* 버튼 배경색 */
        color: #FFFFFF;             /* 버튼 글자 색상 */
        flex: 1;                    /* 버튼 공간 균등 분배 */
        margin: 0;                  /* 버튼 외부 여백 */
        border: none;               /* 버튼 테두리 제거 */
        border-radius: 5px 5px 0 0; /* 버튼 모서리 둥글게 */
        font-size: inherit;         /* 글자 크기 상속 */
        cursor: pointer;            /* 마우스 커서 변경 */
    }

    #ledInput {
        width: 0;           /* 입력창 기본 너비 제거 */
        flex: 2;            /* 입력창 공간 분배 */
        text-align: center; /* 입력값 중앙 정렬 */
        font-size: inherit; /* 글자 크기 상속 */
    }
}

#ledButton {
    width: 100%;          /* 버튼 전체 너비 사용 */
    min-height: 50px;     /* 버튼 최소 높이 */
    margin-top: 10px;     /* 상단 여백 */
    background-color: #2d8d78; /* 버튼 배경색 */
    color: #FFFFFF;       /* 버튼 글자 색상 */
    border: none;        /* 버튼 테두리 제거 */
    border-radius: 5px;  /* 버튼 모서리 둥글게 */
    font-size: inherit;  /* 글자 크기 상속 */
    cursor: pointer;     /* 마우스 커서 변경 */
}
```

<br>

- **주변 Wi-Fi 탐색기 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 119~159번째 줄
  - 탐색기 영역의 여백 및 헤더 배치
  - 탐색 결과 목록의 최대 높이 및 스크롤 설정
  - 탐색 버튼 디자인

```css
/* 탐색기 */
.wifiControl {
    border-top: 1px solid #f6f6f65c;
    margin-top: 20px;
    padding-top: 15px;
}

.wifiScanHeader {
    display: flex;
    justify-content: space-between;
    align-items: center;
}

.wifiScanHeader h3 {
    margin: 0;
}

#wifiScanList {
    list-style: none;
    padding: 0;
    max-height: 240px;
    overflow-y: auto;
}

#wifiScanList li {
    background: #f6f6f663;
    border-radius: 6px;
    padding: 8px 12px;
    margin-bottom: 6px;
}

/* 탐색 버튼 */
#wifiScanButton {
    min-width: 90px;
    min-height: 40px;
    padding: 8px 18px;
    font-size: 15px;
    border-radius: 6px;
    cursor: pointer;
}
```

<br>

- **STA/AP 설정 영역 및 버튼 스타일**

  - 파일: `esp8266/data/style.css`
  - 위치: 160~194번째 줄
  - 설정 영역의 여백과 테두리 구성
  - 하위 메뉴 버튼 디자인 및 활성화 상태에 따른 색상 변경

```css
/* 외부 wifi 설정이랑 자체 ap 설정 관련*/
#staSettings,
#apSettings {
    margin-top: 25px;
}

/* STA/AP 설정 버튼 디자인 */
#staButton,
#apButton {
    flex: 1;
    min-height: 50px;
    padding: 14px 20px;
    font-size: 16px;
    font-weight: bold;
    border: none;
    border-radius: 8px; /* 모서리 둥글게 */
    background-color: #e0e0e0;
    color: #333333;
    cursor: pointer;
}

/* 선택된 버튼 색상 변경 */
#staButton.active,
#apButton.active {
    background-color: #2563eb;
    color: white;
}

/* STA/AP 설정 영역 테두리 및 여백 */
.wifiSettingsBox {
    border: 1px solid #cccccc;
    border-radius: 12px;
    padding: 20px;
    background-color: #ffffff;
}
```

<br>

---

## JavaScript 기반 사용자 이벤트 및 통신 처리

- **상단 메뉴 요소 및 WebSocket 연결 생성**

  - 파일: `esp8266/data/script.js`
  - 위치: 1~9번째 줄
  - 메뉴 버튼 요소 참조 및 현재 접속한 호스트 주소를 활용한 WebSocket 연결 생성

```javascript
const wifiButton = document.getElementById('wifiButton'); // Wi-Fi 설정 버튼
const homeButton = document.getElementById('homeButton'); // 대시보드 버튼

const ws = new WebSocket('ws://' + window.location.hostname + '/ws'); // WebSocket 연결 생성

ws.onopen = function() { // WebSocket 연결이 열렸을 때 실행되는 이벤트 리스너
    console.log('WebSocket 연결 성공'); // 콘솔에 연결 성공 메시지 출력
};
```

<br>

- **대시보드 및 Wi-Fi 설정 화면 전환**

  - 파일: `esp8266/data/script.js`
  - 위치: 10~25번째 줄
  - hidden 속성 및 active 클래스 변경을 활용한 화면 전환

```javascript
wifiButton.addEventListener('click', function() { // Wi-Fi 설정 버튼 클릭 시 실행되는 이벤트 리스너
    document.getElementById('home').hidden = true; // 대시보드 섹션 숨김
    document.getElementById('wifi').hidden = false; // Wi-Fi 설정 섹션 표시

    homeButton.classList.remove('active'); // 대시보드 버튼의 활성화 클래스 제거
    wifiButton.classList.add('active'); // Wi-Fi 설정 버튼에 활성화 클래스 추가
});

homeButton.addEventListener('click', function() { // 대시보드 버튼 클릭 시 실행되는 이벤트 리스너
    document.getElementById('home').hidden = false; // 대시보드 섹션 표시
    document.getElementById('wifi').hidden = true; // Wi-Fi 설정 섹션 숨김

    wifiButton.classList.remove('active'); // Wi-Fi 설정 버튼의 활성화 클래스 제거
    homeButton.classList.add('active'); // 대시보드 버튼에 활성화 클래스 추가
});
```

<br>

- **LED 밝기 조절 요소 및 증감 버튼**

  - 파일: `esp8266/data/script.js`
  - 위치: 26~52번째 줄
  - LED 제어 관련 요소 참조
  - 증감 버튼에 따른 밝기값 변경 및 최소·최대 범위 제한

```javascript
const ledSlider = document.getElementById('ledSlider'); // LED 밝기 조절 슬라이더
const ledValue = document.getElementById('ledValue'); // LED 밝기 값을 표시할 요소

const ledInput = document.getElementById('ledInput'); // LED 밝기 값을 입력할 수 있는 숫자 입력 필드
const ledButton = document.getElementById('ledButton'); // LED 밝기 설정 버튼

const ledMinus1Button = document.getElementById('led_Minus1Button'); // LED 밝기 1 감소 버튼
const ledMinus10Button = document.getElementById('led_Minus10Button'); // LED 밝기 10 감소 버튼
const ledPlus1Button = document.getElementById('led_Plus1Button'); // LED 밝기 1 증가 버튼
const ledPlus10Button = document.getElementById('led_Plus10Button'); // LED 밝기 10 증가 버튼

ledMinus1Button.addEventListener('click', function() { // LED 밝기 1 감소 버튼 클릭 시 실행되는 이벤트 리스너
    ledInput.value = Math.max(0, parseInt(ledInput.value) - 1); // 입력 값을 1 감소시키되, 최소값은 0으로 설정
});

ledMinus10Button.addEventListener('click', function() { // LED 밝기 10 감소 버튼 클릭 시 실행되는 이벤트 리스너
    ledInput.value = Math.max(0, parseInt(ledInput.value) - 10); // 입력 값을 10 감소시키되, 최소값은 0으로 설정
});

ledPlus1Button.addEventListener('click', function() { // LED 밝기 1 증가 버튼 클릭 시 실행되는 이벤트 리스너
    ledInput.value = Math.min(255, parseInt(ledInput.value) + 1); // 입력 값을 1 증가시키되, 최대값은 255로 설정
});

ledPlus10Button.addEventListener('click', function() { // LED 밝기 10 증가 버튼 클릭 시 실행되는 이벤트 리스너
    ledInput.value = Math.min(255, parseInt(ledInput.value) + 10); // 입력 값을 10 증가시키되, 최대값은 255로 설정
});
```

<br>

- **LED 제어 요청 및 슬라이더 이벤트**

  - 파일: `esp8266/data/script.js`
  - 위치: 53~82번째 줄
  - 입력된 LED 밝기값을 0~255 범위로 제한
  - WebSocket 연결 상태 확인 및 LED 제어 명령 전송
  - 슬라이더와 입력창의 값 갱신

```javascript
ledButton.addEventListener('click', function() { // LED 밝기 설정 버튼 클릭 시 실행되는 이벤트 리스너

    console.log('LED 밝기 설정 버튼 클릭됨, 입력 값:', ledInput.value); // 입력 값을 콘솔에 출력

    if (ledInput.value < 0) { // 입력 값이 0보다 작은 경우
        ledInput.value = 0; // 입력 값을 0으로 설정
    } else if (ledInput.value > 255) { // 입력 값이 255보다 큰 경우
        ledInput.value = 255; // 입력 값을 255로 설정
    }

    if (ws.readyState === WebSocket.OPEN) { // WebSocket 연결이 열려 있는 경우
        ws.send("LED:" + ledInput.value); // WebSocket을 통해 LED 밝기 값을 서버로 전송
        // WebSocket 상태 확인 후 로그 출력
        console.log('WebSocket을 통해 LED 밝기 값 전송:', ledInput.value);

    }
    else {
        console.error('WebSocket 연결이 열려 있지 않습니다.');
    }

    ledSlider.value = ledInput.value; // 슬라이더 값을 입력 값으로 설정
    // ledValue.textContent = ledInput.value; // LED 밝기 값을 표시
});

ledSlider.addEventListener('input', function() { // 슬라이더 값이 변경될 때마다 실행되는 이벤트 리스너
    ledInput.value = this.value; // 입력 값을 슬라이더 값으로 설정
    // ledValue.textContent = this.value; // LED 밝기 값을 표시
});
```

<br>

- **초기 온습도 및 LED 상태 조회**

  - 파일: `esp8266/data/script.js`
  - 위치: 83~95번째 줄
  - 웹페이지 최초 접속 시 HTTP 요청을 활용한 초기 상태 표시

```javascript
// ESP8266에서 온습도, LED 데이터를 가져와서 표시하는 함수
function fetchTemperature() { // 온습도 데이터를 가져오는 함수
    fetch('/temperature')
        .then(response => response.json()) // 응답을 JSON으로 변환
        .then(data => {
            document.getElementById('ledValue').textContent = data.ledValue; // LED 밝기 값을 표시
            document.getElementById('temperature').textContent = data.temperature; // 온도 값을 표시
            document.getElementById('humidity').textContent = data.humidity; // 습도 값을 표시
        });
}

fetchTemperature();
```

<br>

- **WebSocket 수신 데이터 및 화면 갱신**

  - 파일: `esp8266/data/script.js`
  - 위치: 96~132번째 줄
  - JSON 데이터 분석 및 Wi-Fi 탐색 결과 분류
  - 탐색 상태 및 남은 재탐색 대기 시간 표시
  - 온습도 및 LED 밝기값 실시간 갱신

```javascript
// WebSocket을 통해 ESP8266에서 데이터 수신 시 웹페이지 갱신
ws.onmessage = function(event) {
    const data = JSON.parse(event.data); // 수신된 JSON 문자열을 JavaScript 객체로 변환

    // Wi-Fi 탐색 결과 수신 및 처리
    if (Array.isArray(data.wifi)) {
        // 이전 탐색 결과 목록 초기화
        document.getElementById('wifiScanList').textContent = '';
        // 탐색된 Wi-Fi 목록 순차 처리
        for (const item of data.wifi) {
            // Wi-Fi 목록 항목 생성
            const li = document.createElement('li');
            li.textContent = item.ssid + item.rssi + " dBm ";
            document.getElementById('wifiScanList').appendChild(li);

        }
        if (data.status === -2) { // 탐색 실패
            document.getElementById('wifiScanStatus').textContent = '탐색 실패';
        } else if (data.status === 0) { // 발견된 Wi-Fi 없음
            document.getElementById('wifiScanStatus').textContent = '발견된 Wi-Fi 없음';
        } else if (data.status > 0) { // 탐색 완료
            document.getElementById('wifiScanStatus').textContent = '탐색 완료';
        }

        // 재탐색 대기 시간 표시
        if (data.wait > 0) {
            document.getElementById('wifiScanStatus').textContent = '이전 탐색 결과 (' + data.wait + '초 후 재탐색 가능)';
        }

        return;
    }

    document.getElementById('temperature').textContent = data.temperature; // 온도 갱신
    document.getElementById('humidity').textContent = data.humidity; // 습도 갱신
    document.getElementById('ledValue').textContent = data.ledValue; // LED 밝기 갱신
};
```

<br>

- **외부 Wi-Fi 연결 상태 조회**

  - 파일: `esp8266/data/script.js`
  - 위치: 133~157번째 줄
  - 외부 Wi-Fi 연결 상태 표시 요소 참조
  - 2초 주기로 외부 Wi-Fi 연결 상태, SSID 및 IP 주소 갱신

```javascript
// Wi-Fi 설정 관련 요소 가져오기
const wifiForm = document.getElementById('wifiForm'); // Wi-Fi 설정 폼
const wifiFormStatus = document.getElementById('status'); // Wi-Fi 설정 상태 표시 요소
const wifiStatus = document.getElementById('wifiStatus'); // Wi-Fi 상태를 표시할 요소
const wifiSSID = document.getElementById('wifiSSID'); // 연결된 Wi-Fi SSID를 표시할 요소
const ipAddress = document.getElementById('ipAddress'); // IP 주소를 표시할 요소

// Wi-Fi 상태 업데이트
function updateWiFiStatus() {
    fetch('/wifi_status')
        .then(response => response.json())
        .then(data => {
            wifiStatus.textContent = data.status; // Wi-Fi 상태 표시
            wifiSSID.textContent = data.ssid; // 연결된 Wi-Fi SSID 표시
            ipAddress.textContent = data.ip; // IP 주소 표시
        })
        .catch(error => {
            console.error('Error fetching Wi-Fi status:', error); // 오류 발생 시 콘솔에 출력
        });
}

// 페이지 로드 시 Wi-Fi 상태 업데이트
updateWiFiStatus();
setInterval(updateWiFiStatus, 2000); // 2초마다 Wi-Fi 상태 업데이트
```

<br>

- **외부 Wi-Fi 설정 정보 전송**

  - 파일: `esp8266/data/script.js`
  - 위치: 158~181번째 줄
  - SSID 및 비밀번호 추출
  - JSON 형식의 HTTP POST 요청 전송 및 응답 메시지 표시

```javascript
// Wi-Fi 설정 폼 제출 이벤트 처리
wifiForm.addEventListener('submit', function(event) {
    event.preventDefault(); // 폼 제출 기본 동작 방지
    const ssid = document.getElementById('ssid').value; // SSID 값 가져오기
    const password = document.getElementById('password').value; // 비밀번호 값 가져오기

    fetch('/api/wifi', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify({ ssid: ssid, password: password }) // Wi-Fi 설정 정보를 JSON 형식으로 전송
    })
    .then(response => response.json()) // 응답을 JSON으로 변환
    .then(data => {
        wifiFormStatus.textContent = data.message; // 서버에서 반환된 메시지를 상태 요소에 표시
        updateWiFiStatus(); // Wi-Fi 상태 업데이트
    })
    .catch(error => {
        console.error('Error setting Wi-Fi:', error); // 오류 발생 시 콘솔에 출력
        wifiFormStatus.textContent = 'Wi-Fi 설정 중 오류 발생';
    });
});
```

<br>

- **주변 Wi-Fi 탐색 요청**

  - 파일: `esp8266/data/script.js`
  - 위치: 182~192번째 줄
  - 탐색 버튼 클릭 시 WebSocket 연결 상태 확인 및 WIFI_SCAN 명령 전송

```javascript
// 주변 Wi-Fi 탐색 버튼 요소 가져오기
const wifiScanButton = document.getElementById('wifiScanButton');

// Wi-Fi 탐색 버튼 클릭 이벤트 처리
wifiScanButton.addEventListener('click', function() {
    if (ws.readyState === WebSocket.OPEN) {
        document.getElementById('wifiScanStatus').textContent = '탐색 중...';
        ws.send("WIFI_SCAN");
    }
});
```

<br>

- **STA/AP 설정 화면 및 탐색 영역 전환**

  - 파일: `esp8266/data/script.js`
  - 위치: 193~220번째 줄
  - STA/AP 설정 버튼의 활성화 상태 변경
  - hidden 속성을 활용한 설정 영역 전환
  - 자체 AP 설정 화면에서 주변 Wi-Fi 탐색 영역 숨김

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

<br>

- **자체 AP 상태 조회**

  - 파일: `esp8266/data/script.js`
  - 위치: 221~240번째 줄
  - 자체 AP 설정 폼 및 상태 표시 요소 참조
  - 2초 주기로 현재 AP 이름 및 IP 주소 조회

```javascript
const apForm = document.getElementById('apForm');
const apFormStatus = document.getElementById('apStatus');

// AP 상태 업데이트
function updateAPStatus() {
    fetch('/ap_status')
        .then(response => response.json())
        .then(data => {
            document.getElementById('apSSID').textContent = data.ssid;
            document.getElementById('apIpAddress').textContent = data.ip;
        })
        .catch(error => {
            console.error('Error fetching Wi-Fi status:', error); // 오류 발생 시 콘솔에 출력
        });
}

// 페이지 로드 시 AP 상태 업데이트
updateAPStatus();
setInterval(updateAPStatus, 2000); // 2초마다 AP 상태 업데이트
```

<br>

- **자체 AP 설정 정보 전송**

  - 파일: `esp8266/data/script.js`
  - 위치: 241~263번째 줄
  - AP 이름 및 비밀번호를 JSON으로 구성
  - HTTP POST 요청을 전송하고 응답 메시지 및 AP 상태 갱신

```javascript
// AP 설정 폼 제출 이벤트 처리
apForm.addEventListener('submit', function(event) {
    event.preventDefault(); // 폼 제출 기본 동작 방지
    const ssid = document.getElementById('apSsid').value; // SSID 값 가져오기
    const password = document.getElementById('apPassword').value; // 비밀번호 값 가져오기

    fetch('/api/ap', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify({ ssid: ssid, password: password }) // AP 설정 정보를 JSON 형식으로 전송
    })
    .then(response => response.json()) // 응답을 JSON으로 변환
    .then(data => {
        apFormStatus.textContent = data.message; // 서버에서 반환된 메시지를 상태 요소에 표시
        updateAPStatus(); // AP 상태 업데이트
    })
    .catch(error => {
        console.error('Error setting Wi-Fi:', error); // 오류 발생 시 콘솔에 출력
        apFormStatus.textContent = 'AP 설정 중 오류 발생';
    });
});
```

<br>

---

[README로 돌아가기](../README.md#web-ui-link)
