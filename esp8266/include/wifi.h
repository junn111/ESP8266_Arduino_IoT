// Wi-Fi 및 EEPROM 관련 라이브러리와 함수 선언
#pragma once

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <EEPROM.h>

bool isWiFiConnected();
void setAPSettings(String newSSID, String newPassword);
void setWiFiSettings(String newSSID, String newPassword);
void wifiInit();
void wifiUpdate();
bool startWiFiScan();
unsigned long getScanWait();
String getWiFiScanResults();
