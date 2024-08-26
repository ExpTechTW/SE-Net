#include "HardwareSerial.h"
#include "esp32-hal.h"
#include "Utility.h"

void sendDataTask(void* parameter) {
  while (true) {
    xSemaphoreTake(dataReady, portMAX_DELAY);
    debugPrintData();
    createAndSendJsonData();
    switchDataBuffers();
  }
}

void debugPrintData() {
#if DEBUG
  // for (int i = 0; i < DATA_SIZE; i++) {
  //   Serial.printf("%0.2f %0.2f %0.2f %d %llu %llu %d\n",
  //                 currentX[i], currentY[i], currentZ[i], WiFi.status(), static_cast<unsigned long long>(time_local), static_cast<unsigned long long>(millis()), needReconnect ? 1 : 0);
  // }
#endif
}

void createAndSendJsonData() {
  JsonArray xArray = globalDocData.createNestedArray("X");
  JsonArray yArray = globalDocData.createNestedArray("Y");
  JsonArray zArray = globalDocData.createNestedArray("Z");
  for (int i = 0; i < DATA_SIZE; i++) {
    xArray.add(String(currentX[i], 2));
    yArray.add(String(currentY[i], 2));
    zArray.add(String(currentZ[i], 2));
  }

  globalDocData["type"] = "data";
  globalDocData["id"] = chipId;
  globalDocData["time"] = *currentTimestamp;

  String md5;
  String dataToSend;
  serializeJson(globalDocData, md5);
  md5 = md5 + "-exptech-2023-11-01-" + Token;
  Serial.println(md5);
  globalDocData["md5"] = computeMD5(md5.c_str());
  Serial.println(computeMD5(md5.c_str()));
  serializeJson(globalDocData, dataToSend);

  const char* mqttDataLast = dataToSend.c_str();
  mqttClient.publish(mqtt_topic, mqttDataLast, true);
  backupMqttClient.publish(mqtt_topic, mqttDataLast, true);

  globalDocData.clear();
}

void switchDataBuffers() {
  if (currentX == xData1) {
    currentX = xData2;
    currentY = yData2;
    currentZ = zData2;
    currentTimestamp = &timestamp2;
  } else {
    currentX = xData1;
    currentY = yData1;
    currentZ = zData1;
    currentTimestamp = &timestamp1;
  }
  currentIndex = 0;
}

int64_t now() {
  int64_t currentMillis = millis();
  if (currentMillis < lastMillis) overflowOffset += 0x100000000LL;
  lastMillis = currentMillis;
  return time_ntp + currentMillis + overflowOffset - time_local;
}
