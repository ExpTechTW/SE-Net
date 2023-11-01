#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include "Config.h"

#include <WiFi.h>
#include <esp_task_wdt.h>

extern volatile bool needReconnect;
extern String ssid2, pass2;

void connectToWiFi();
void WiFiEvent(WiFiEvent_t event);

#endif
