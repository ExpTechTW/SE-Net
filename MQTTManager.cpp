#include "WString.h"
#include "MQTTManager.h"

void MqttTask(void* parameter) {
  for (;;) {
    if (!needReconnect) {
      if (!mqttClient.connected()) mqttReconnect();
      else mqttClient.loop();
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void backupMqttTask(void* parameter) {
  for (;;) {
    if (!needReconnect) {
      if (!backupMqttClient.connected()) backupMqttReconnect();
      else backupMqttClient.loop();
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String receivedMessage = String((char*)payload).substring(0, length);
#if DEBUG
  Serial.println("MQTT message received: " + receivedMessage);
#endif
  DeserializationError error = deserializeJson(globalDocServer, receivedMessage);

  if (!error) {
    String type = globalDocServer["type"].as<String>();
    if (type.indexOf("ntp") != -1) {
      time_ntp = globalDocServer["time"].as<int64_t>();
      time_local = millis();
      status();
    } else if (type == "ota") {
      handleOTAUpdate(globalDocServer["url"].as<String>());
    } else if (type == "wifi") {
      NVS.setString("ssid", globalDocServer["ssid"].as<String>());
      NVS.setString("pass", globalDocServer["pass"].as<String>());
      ssid2 = globalDocServer["ssid"].as<String>();
      pass2 = globalDocServer["pass"].as<String>();
    } else if (type == "restart") {
      ESP.restart();
    } else if (type == "token") {
      Token = globalDocServer["token"].as<String>();
      NVS.setString("token", Token);
    }
  } else {
#if DEBUG
    Serial.println("Failed to parse JSON");
#endif
  }
  globalDocServer.clear();
}


void mqttReconnect() {
  if (MqttTry) return;
  MqttTry = true;
  digitalWrite(LED_BUILTIN, LOW);
#if DEBUG
  Serial.println("嘗試 MQTT 連接...");
#endif
  if (mqttClient.connect(String(chipId).c_str())) {
    mqttClient.subscribe(String(chipId).c_str());
    mqttClient.subscribe("ntp");
#if DEBUG
    Serial.println("已連接");
#endif
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
#if DEBUG
    Serial.println("失敗, rc=" + String(mqttClient.state()));
#endif
  }
  MqttTry = false;
}

void backupMqttReconnect() {
  if (backupMqttTry) return;
  backupMqttTry = true;
  digitalWrite(LED_BUILTIN, LOW);
#if DEBUG
  Serial.println("嘗試備援 MQTT 連接...");
#endif
  if (backupMqttClient.connect(String(chipId).c_str())) {
    backupMqttClient.subscribe(String(chipId).c_str());
    backupMqttClient.subscribe("ntp");
#if DEBUG
    Serial.println("備援已連接");
#endif
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
#if DEBUG
    Serial.println("備援失敗, rc=" + String(backupMqttClient.state()));
#endif
  }
  backupMqttTry = false;
}

void handleOTAUpdate(const String& url) {
  t_httpUpdate_return ret = ESPhttpUpdate.update(url);
  switch (ret) {
    case HTTP_UPDATE_FAILED:
#if DEBUG
      Serial.printf("HTTP_UPDATE_FAILED Error (%d): %s\n", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
#endif
      break;
    case HTTP_UPDATE_NO_UPDATES:
#if DEBUG
      Serial.println("HTTP_UPDATE_NO_UPDATES");
#endif
      break;
    case HTTP_UPDATE_OK:
#if DEBUG
      Serial.println("HTTP_UPDATE_OK");
#endif
      break;
  }
}

void status() {
  if (millis() - lastStatus > 60000) {
    lastStatus = millis();
    globalDocStatus["type"] = "status";
    globalDocStatus["ver"] = Ver;
    globalDocStatus["id"] = chipId;
    globalDocStatus["rssi"] = WiFi.RSSI();
    globalDocStatus["wifi"] = WiFi.SSID();
    globalDocStatus["ssid"] = NVS.getString("ssid");
    globalDocStatus["pass"] = NVS.getString("pass");
    globalDocStatus["model"] = Model;
    globalDocStatus["mac"] = WiFi.macAddress();
    globalDocStatus["ip"] = WiFi.localIP().toString();
    String md5;
    String dataToSend;
    serializeJson(globalDocStatus, md5);
    md5 = md5 + "-exptech-2023-11-01-" + Token;
    globalDocStatus["md5"] = computeMD5(md5.c_str());
    serializeJson(globalDocStatus, dataToSend);
    const char* mqttData = dataToSend.c_str();
    mqttClient.publish(mqtt_topic, mqttData, true);
    backupMqttClient.publish(mqtt_topic, mqttData, true);
    globalDocStatus.clear();
  }
}
