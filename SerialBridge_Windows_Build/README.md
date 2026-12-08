# Serial Bridge Manager v1.2

## 1. 프로그램 소개

Serial Bridge Manager는 Windows PC에 연결된 두 시리얼 장치 사이의 데이터를 양방향으로 중계하고 모니터링하는 GUI 프로그램입니다. ESP8266과 Arduino UNO 사이의 통신 테스트 및 디버깅을 목적으로 구성되어 있으며, 다른 시리얼 장치에도 사용할 수 있습니다.

### 통신 구성도

```text
ESP8266 <-- USB/Serial --> Windows PC <-- USB/Serial --> Arduino UNO
                         Serial Bridge
                            Manager
```

각 장치는 서로 다른 COM 포트에 연결합니다. 프로그램은 수신한 바이트를 변경하지 않고 반대편 포트로 전달합니다.

## 2. 주요 기능

- COM 포트 검색 및 선택
- 장치별 Baud Rate 설정
- 양방향 시리얼 데이터 중계 및 방향별 로그 표시
- ASCII / HEX 표시 전환 및 타임스탬프 표시 설정
- 방향별 전송 바이트 수 확인 및 로그 삭제
- 멀티스레드 기반 송수신 및 통신 오류 표시
- 방향별 최근 5,000개 로그 항목 유지

## 3. 파일 구성

```text
SerialBridge/
├── SerialBridgeManager.py    # 프로그램 소스 코드
├── Build_SerialBridge.bat    # Windows EXE 자동 빌드 스크립트
└── README.md                # 사용 및 빌드 안내
```

## 4. 빌드 환경 및 준비 사항

- Windows PC
- Python 3 (Tkinter 및 pip 포함, `py` 명령 사용 가능)
- PowerShell (배포용 ZIP 생성에 사용)
- 인터넷 연결 (최초 의존성 설치 시)
- 시리얼 장치에 맞는 USB 드라이버 (실제 통신 시)

Python은 [공식 홈페이지](https://www.python.org/downloads/windows/)에서 설치할 수 있습니다. 설치 후 명령 프롬프트(CMD)에서 다음 명령으로 환경을 확인합니다.

```bat
py --version
py -m pip --version
py -m tkinter
```

마지막 명령에서 Tkinter 테스트 창이 열리면 창을 닫습니다.

## 5. Windows 실행 파일(EXE) 생성

1. `SerialBridgeManager.py`와 `Build_SerialBridge.bat`를 같은 폴더에 저장합니다.
2. `Build_SerialBridge.bat`를 더블 클릭합니다.
3. 필요한 라이브러리(PySerial, PyInstaller)가 자동 설치됩니다.
4. PyInstaller가 단일 EXE 파일을 생성합니다.
5. 배포용 ZIP 파일이 생성되고, 완료 후 `dist` 폴더가 자동으로 열립니다.

정상적으로 완료되면 다음 메시지가 표시됩니다.

```text
Build completed successfully!
EXE : dist\SerialBridgeManager.exe
ZIP : dist\SerialBridgeManager.zip
```

### 빌드 결과물

```text
SerialBridge/
├── SerialBridgeManager.py
├── Build_SerialBridge.bat
├── README.md
├── SerialBridgeManager.spec
├── build/
└── dist/
    ├── SerialBridgeManager.exe
    └── SerialBridgeManager.zip
```

| 항목 | 설명 |
| --- | --- |
| `SerialBridgeManager.exe` | Windows GUI 실행 파일 |
| `SerialBridgeManager.zip` | EXE를 포함한 배포용 압축 파일 |
| `SerialBridgeManager.spec` | PyInstaller 자동 생성 빌드 설정 |
| `build/` | 빌드 중간 산출물 |

`.spec`, `build/`, `dist/`는 재빌드 시 생성할 수 있습니다. 단, 필요한 기존 EXE 또는 ZIP은 삭제 전에 백업하십시오.

### 실행 파일 배포

빌드된 `SerialBridgeManager.exe` 또는 `SerialBridgeManager.zip`을 공유하면 됩니다. ZIP을 받은 사용자는 압축을 해제한 뒤 EXE를 실행합니다. 일반적으로 대상 Windows PC에 Python을 별도로 설치할 필요는 없지만, 운영체제 및 아키텍처 호환성과 USB 드라이버는 확인해야 합니다.

## 6. Python 소스 코드 직접 실행 (선택 사항)

EXE를 생성하지 않고 실행하려면 해당 폴더에서 CMD를 열고 다음 명령을 실행합니다.

```bat
py -m pip install pyserial
py SerialBridgeManager.py
```

## 7. 프로그램 사용 방법

1. ESP8266과 Arduino UNO를 각각 PC의 USB 포트에 연결합니다.
2. `SerialBridgeManager.exe`를 실행합니다.
3. `Refresh Ports`를 눌러 COM 포트 목록을 갱신합니다.
4. 각 장치에 해당하는 서로 다른 COM 포트를 선택합니다.
5. 각 장치의 펌웨어에 설정된 Baud Rate를 입력하거나 선택합니다.
6. `Start Bridge`를 누릅니다. 연결에 성공하면 `Bridge running` 상태가 표시됩니다.
7. 양쪽 로그 창에서 송수신 데이터를 확인합니다.
8. 종료하려면 `Stop Bridge`를 누르고 `Disconnected` 상태를 확인합니다.

### 화면 기능

| 항목 | 설명 |
| --- | --- |
| COM Port | 연결할 시리얼 포트 선택 |
| Baud Rate | 장치별 통신 속도 설정 |
| Refresh Ports | 포트 목록 갱신 |
| Start Bridge / Stop Bridge | 중계 시작 / 종료 |
| ASCII / HEX | 로그 표시 형식 변경 (기존 로그에도 적용) |
| Timestamp | 시:분:초.밀리초 표시 여부 |
| ESP → Arduino | ESP8266에서 Arduino 방향으로 전달된 데이터 |
| Arduino → ESP | Arduino에서 ESP8266 방향으로 전달된 데이터 |
| bytes forwarded | 방향별 누적 전송 바이트 수 (중계 시작 시 초기화) |
| Clear | 해당 방향의 로그 및 미출력 버퍼 삭제 (바이트 수는 유지) |

## 8. 시리얼 통신 설정

| 항목 | 설정 |
| --- | --- |
| 기본 Baud Rate | 9600 bps (양쪽 개별 설정 가능) |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Flow Control | None |
| DTR / RTS | 포트 열기 전 False로 설정 |

Baud Rate 선택 목록: `9600`, `19200`, `38400`, `57600`, `74880`, `115200`, `230400`, `460800`. 다른 양의 정수도 직접 입력할 수 있으며, 실제 지원 여부는 장치와 드라이버에 따라 달라집니다.

### 로그 표시 예시

`HELLO\r\n` 수신 시 (타임스탬프 생략):

```text
ASCII : HELLO
HEX   : 48 45 4C 4C 4F 0D 0A
```

ASCII 모드에서는 끝의 CRLF를 생략하고 출력 불가능한 바이트를 이스케이프 형식으로 표시합니다. 표시 형식 변경은 실제 전달 데이터에 영향을 주지 않습니다.

## 9. 문제 해결

| 증상 | 확인 사항 |
| --- | --- |
| `py` 명령을 찾을 수 없음 | Python 설치 및 Python 실행 명령 설정 확인 |
| 라이브러리 설치 실패 | 인터넷 연결, pip 및 설치 권한 확인 |
| Build or compression failed | CMD에 표시된 오류 확인. PyInstaller, PowerShell, 폴더 쓰기 권한 확인 |
| COM 포트가 표시되지 않음 | USB 케이블, 드라이버, 장치 관리자 확인 후 Refresh Ports 실행 |
| Connection error / Access denied | Arduino IDE 시리얼 모니터 등 COM 포트를 점유한 프로그램 종료 |
| Port error | 서로 다른 두 COM 포트를 선택했는지 확인 |
| 데이터가 깨짐 | 장치별 Baud Rate 및 8N1 설정 확인 |
| 데이터는 전달되지만 로그가 늦게 표시됨 | CRLF 종료 문자 사용 여부 확인 |
| Serial error | USB 연결 및 장치 상태 확인 후 중계 재시작 |

## 10. 사용 시 주의사항

- 로그는 CRLF(`\r\n`) 기준으로 분리됩니다. CRLF가 없는 데이터는 버퍼가 65,536바이트를 초과하거나 중계가 종료될 때 출력될 수 있습니다. HEX 모드에도 동일하게 적용됩니다.
- 로그 큐가 가득 차면 일부 로그 묶음이 생략될 수 있습니다. 이 경우 상태 표시줄에 `log chunks omitted`가 표시됩니다. 로그 누락 자체가 전송 실패를 의미하지는 않습니다.
- 타임스탬프는 PC에서 기록한 데이터 묶음의 처리 시각이며 장치 자체의 송신 시각은 아닙니다. 종료 시 남은 버퍼에는 종료 처리 시각이 적용됩니다.
- 로그 파일 저장, 수동 송신, 자동 재연결 기능은 현재 버전에 포함되어 있지 않습니다.
- 장치에 따라 COM 포트를 열 때 리셋이 발생할 수 있습니다.
- 이 안내서는 제공된 소스 코드와 빌드 스크립트를 기준으로 작성되었습니다. 실제 Windows 빌드 및 하드웨어 통신은 사용 환경에서 확인해야 합니다.

## 11. 사용 기술

- Python 3 / Tkinter
- PySerial
- Threading / Queue
- PyInstaller
- Windows Batch / PowerShell
