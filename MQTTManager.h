#ifndef WEBSOCKETMANAGER_H
#define WEBSOCKETMANAGER_H

#include "Config.h"
#include "Tool.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <ArduinoNvs.h>
#include <ESP32httpUpdate.h>
#include <PubSubClient.h>
#include <WiFi.h>

extern volatile bool needReconnect, webSocketIsConnected, backupWebSocketIsConnected, backupMqttTry, MqttTry;

extern PubSubClient mqttClient;
extern PubSubClient backupMqttClient;

extern StaticJsonDocument<4096> globalDocData, globalDocStatus;
extern StaticJsonDocument<2048> globalDocServer;

extern int64_t time_ntp, time_local, lastStatus;

extern uint32_t chipId;

extern String Token, ssid2, pass2;


void MqttTask(void* parameter);
void backupMqttTask(void* parameter);
void status();
void backupMqttReconnect();
void mqttReconnect();

void handleOTAUpdate(const String& url);
void mqttCallback(char* topic, byte* payload, unsigned int length);

#endif
