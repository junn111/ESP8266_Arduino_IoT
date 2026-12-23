const wifiButton = document.getElementById('wifiButton'); // Wi-Fi 설정 버튼
const homeButton = document.getElementById('homeButton'); // 대시보드 버튼

const ws = new WebSocket('ws://' + window.location.hostname + '/ws'); // WebSocket 연결 생성

ws.onopen = function() { // WebSocket 연결이 열렸을 때 실행되는 이벤트 리스너
    console.log('WebSocket 연결 성공'); // 콘솔에 연결 성공 메시지 출력
};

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

// 주변 Wi-Fi 탐색 버튼 요소 가져오기
const wifiScanButton = document.getElementById('wifiScanButton');

// Wi-Fi 탐색 버튼 클릭 이벤트 처리
wifiScanButton.addEventListener('click', function() {
    if (ws.readyState === WebSocket.OPEN) {
        document.getElementById('wifiScanStatus').textContent = '탐색 중...';
        ws.send("WIFI_SCAN");
    }
});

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