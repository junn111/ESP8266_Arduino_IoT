
@echo off
setlocal
cd /d "%~dp0"

echo ========================================
echo Serial Bridge Manager Build
echo ========================================

echo [1/3] Installing dependencies...
py -m pip install pyserial pyinstaller
if errorlevel 1 goto fail

echo [2/3] Building executable...
py -m PyInstaller --noconfirm --clean --onefile --windowed --name SerialBridgeManager SerialBridgeManager.py
if errorlevel 1 goto fail

if not exist "dist\SerialBridgeManager.exe" goto fail

echo [3/3] Creating ZIP archive...
powershell -NoProfile -Command "$ErrorActionPreference = 'Stop'; Compress-Archive -LiteralPath 'dist\SerialBridgeManager.exe' -DestinationPath 'dist\SerialBridgeManager.zip' -Force"
if errorlevel 1 goto fail

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo EXE : dist\SerialBridgeManager.exe
echo ZIP : dist\SerialBridgeManager.zip
echo ========================================

explorer "%~dp0dist"
pause
exit /b 0

:fail
echo.
echo ========================================
echo Build or compression failed.
echo Check the error messages above.
echo ========================================
pause
exit /b 1
