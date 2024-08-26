#include "Config.h"
#include "MPUManager.h"
#include "Utility.h"
#include "WiFiManager.h"
#include "MQTTManager.h"

#include <Adafruit_MPU6050.h>
#include <ArduinoNvs.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_task_wdt.h>

WiFiClient mqttWiFiClient;
WiFiClient backupMqttWiFiClient;
PubSubClient mqttClient(mqttWiFiClient);
PubSubClient backupMqttClient(backupMqttWiFiClient);
Adafruit_MPU6050 mpu;

hw_timer_t* timer = NULL;
SemaphoreHandle_t dataReady;

volatile bool webSocketIsConnected = false, backupWebSocketIsConnected = false, readMPUFlag = false, needReconnect = true, MqttTry = false, backupMqttTry = false;
volatile int currentIndex = 0, ntp_times = 0;

float xData1[DATA_SIZE], yData1[DATA_SIZE], zData1[DATA_SIZE];
float xData2[DATA_SIZE], yData2[DATA_SIZE], zData2[DATA_SIZE];
float *currentX = xData1, *currentY = yData1, *currentZ = zData1;
float AvgX, AvgY, AvgZ = 0;

int64_t timestamp1 = 0, timestamp2 = 0, *currentTimestamp = &timestamp1;
int64_t time_ntp = 0, time_local = 0, lastMillis = 0, lastStatus = 0, overflowOffset = 0;

uint32_t chipId = 0;

StaticJsonDocument<4096> globalDocData, globalDocStatus;
StaticJsonDocument<2048> globalDocServer;
String Token = "", ssid2 = "", pass2 = "";

void initialize() {
  setCpuFrequencyMhz(240);
  for (int i = 0; i < 17; i = i + 8) chipId |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
  NVS.begin();
  Serial.begin(115200);
#if DEBUG
  Serial.println("Version => " + String(Ver) + " | ID => " + String(chipId));
#endif
  pinMode(LED_BUILTIN, OUTPUT);
  ssid2 = NVS.getString("ssid").isEmpty() ? "exptech" : NVS.getString("ssid");
  pass2 = NVS.getString("pass").isEmpty() ? "1234567890" : NVS.getString("pass");
  Token = NVS.getString("token");
  mpu.begin();
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_10_HZ);
  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(mqttCallback);
  backupMqttClient.setServer(backup_mqtt_server, mqtt_port);
  backupMqttClient.setCallback(mqttCallback);
  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 50000, true);
  timerAlarmEnable(timer);
  xTaskCreate(MqttTask, "MqttTask", 10000, NULL, 1, NULL);
  xTaskCreate(backupMqttTask, "BackupMqttTask", 10000, NULL, 1, NULL);
  xTaskCreate(Task, "Task", 10000, NULL, 1, NULL);
  xTaskCreate(Task_2, "Task_2", 10000, NULL, 2, NULL);
  dataReady = xSemaphoreCreateBinary();
  xTaskCreate(sendDataTask, "SendDataTask", 40000, NULL, 2, NULL);
  esp_task_wdt_init(10, true);
  esp_task_wdt_add(NULL);
  WiFi.onEvent(WiFiEvent);
}

void setup() {
  initialize();
}

void Task(void* parameter) {
  for (;;) {
    if (millis() - time_local > 65000) abort();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void Task_2(void* parameter) {
  for (;;) {
    if (millis() - time_local > 65000) abort();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void loop() {
  esp_task_wdt_reset();
  if (WiFi.status() != WL_CONNECTED) {
    needReconnect = true;
    digitalWrite(LED_BUILTIN, HIGH);
    connectToWiFi();
  } else {
    needReconnect = false;
    digitalWrite(LED_BUILTIN, LOW);
  }
  if (readMPUFlag) readMPU();
  if (millis() - time_local > 65000) abort();
}