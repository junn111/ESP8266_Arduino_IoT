        const wifiButton = document.getElementById('wifiButton'); // Wi-Fi 설정 버튼
        const homeButton = document.getElementById('homeButton'); // 대시보드 버튼
        
        wifiButton.addEventListener('click', function() { // Wi-Fi 설정 버튼 클릭 시 실행되는 이벤트 리스너
            document.getElementById('home').hidden = true; // 대시보드 섹션 숨김
            document.getElementById('wifi').hidden = false; // Wi-Fi 설정 섹션 표시 
        });
        homeButton.addEventListener('click', function() { // 대시보드 버튼 클릭 시 실행되는 이벤트 리스너
            document.getElementById('home').hidden = false; // 대시보드 섹션 표시
            document.getElementById('wifi').hidden = true; // Wi-Fi 설정 섹션 숨김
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
            
            fetch('/led?value=' + ledInput.value) // LED 밝기 값을 ESP8266로 전송
                .then(response => response.json()) // 응답을 JSON으로 변환
                .then(data => { // 응답 데이터를 콘솔에 출력
                    data.success ? console.log('LED 밝기 설정 성공') : console.error('LED 밝기 설정 실패'); // 성공 여부에 따라 콘솔에 출력
                if (data.success) {
                    data.brightness !== undefined && console.log('설정된 LED 밝기 값:', data.brightness); // 설정된 LED 밝기 값을 콘솔에 출력
                    ledValue.textContent = data.brightness; // LED 밝기 값을 표시
                }
                    console.log(data); // 서버에서 반환된 메시지를 콘솔에 출력
                });

            ledSlider.value = ledInput.value; // 슬라이더 값을 입력 값으로 설정
            // ledValue.textContent = ledInput.value; // LED 밝기 값을 표시
        });

        ledSlider.addEventListener('input', function() { // 슬라이더 값이 변경될 때마다 실행되는 이벤트 리스너
            ledInput.value = this.value; // 입력 값을 슬라이더 값으로 설정
            // ledValue.textContent = this.value; // LED 밝기 값을 표시
            
            /*
        fetch('/led?value=' + ledSlider.value) // LED 밝기 값을 ESP8266로 전송
            .then(response => response.text()) // 응답을 텍스트로 변환
            .then(data => { // 응답 데이터를 콘솔에 출력
                console.log(data); // 서버에서 반환된 메시지를 콘솔에 출력
            });
            */
        });
        

        // ESP8266에서 온습도, LED 데이터를 가져와서 표시하는 함수
        function fetchTemperature() { // 온습도 데이터를 가져오는 함수
            fetch('/temperature')
                .then(response => response.json()) // 응답을 JSON으로 변환
                .then(data => {
                    // document.getElementById('ledValue').textContent = data.ledValue; // LED 밝기 값을 표시
                    document.getElementById('temperature').textContent = data.temperature; // 온도 값을 표시
                    document.getElementById('humidity').textContent = data.humidity; // 습도 값을 표시
                });
        }

        

        fetchTemperature();
        // 2초마다 온습도 갱신
        setInterval(fetchTemperature, 2000); // 2초마다 온습도 데이터를 갱신

        // Wi-Fi 설정 관련 요소 가져오기
        const wifiForm = document.getElementById('wifiForm'); // Wi-Fi 설정 폼
        const status = document.getElementById('status'); // Wi-Fi 설정 상태를 표시할 요소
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
                status.textContent = data.message; // 서버에서 반환된 메시지를 상태 요소에 표시
                updateWiFiStatus(); // Wi-Fi 상태 업데이트
            })
            .catch(error => {
                console.error('Error setting Wi-Fi:', error); // 오류 발생 시 콘솔에 출력
                status.textContent = 'Wi-Fi 설정 중 오류 발생';
            });
        });