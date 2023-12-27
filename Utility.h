#ifndef UTILITY_H
#define UTILITY_H

#include "Config.h"
#include "Tool.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_task_wdt.h>

extern SemaphoreHandle_t dataReady;

extern volatile bool webSocketIsConnected, backupWebSocketIsConnected, readMPUFlag;
extern volatile int currentIndex;

extern PubSubClient mqttClient;
extern PubSubClient backupMqttClient;

extern StaticJsonDocument<4096> globalDocData;

extern float *currentX, *currentY, *currentZ;
extern float xData1[DATA_SIZE], yData1[DATA_SIZE], zData1[DATA_SIZE];
extern float xData2[DATA_SIZE], yData2[DATA_SIZE], zData2[DATA_SIZE];

extern int64_t *currentTimestamp, timestamp1, timestamp2;
extern int64_t overflowOffset, time_ntp, time_local, lastMillis;

extern const char *mqttDataLast;

extern uint32_t chipId;

extern String Token;

void sendDataTask(void *parameter);
int64_t now();

void debugPrintData();
void createAndSendJsonData();
void switchDataBuffers();

#endif
