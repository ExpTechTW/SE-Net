#ifndef WEBSOCKETMANAGER_H
#define WEBSOCKETMANAGER_H

#include "Config.h"
#include "Tool.h"

#include <esp_task_wdt.h>
#include <Arduino.h>
#include <ArduinoJson.h>
#include <ArduinoNvs.h>
#include <ESP32httpUpdate.h>
#include <WebSocketsClient.h>
#include <WiFi.h>

extern WebSocketsClient webSocket;
extern WebSocketsClient backup_webSocket;

extern StaticJsonDocument<4096> globalDocData, globalDocStatus;
extern StaticJsonDocument<2048> globalDocServer;

extern int64_t time_ntp, time_local, lastStatus;

extern uint32_t chipId;

extern String Token, ssid2, pass2;

void status();
void WSTask(void* parameter);
void backupWSTask(void* parameter);
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length);
void backup_webSocketEvent(WStype_t type, uint8_t * payload, size_t length);
void handle_ws(WStype_t type, uint8_t * payload, size_t length);

void handleOTAUpdate(const String& url);

#endif
