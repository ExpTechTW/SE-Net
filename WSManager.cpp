#include "WString.h"
#include "WSManager.h"

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
  handle_ws(type, payload, length);
}

void backup_webSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
  handle_ws(type, payload, length);
}

void handle_ws(WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_TEXT:
      {
        String receivedMessage = String((char*)payload).substring(0, length);
        DeserializationError error = deserializeJson(globalDocServer, receivedMessage);

        if (!error) {
          String type = globalDocServer["type"].as<String>();
          if (type.indexOf("ntp") != -1) {
            time_ntp = globalDocServer["time"].as<int64_t>();
            time_local = millis();
            status();
          } else if (type == "ota") {
            esp_task_wdt_delete(NULL);
            handleOTAUpdate(globalDocServer["url"].as<String>());
          } else if (type == "wifi") {
            NVS.setString("ssid", globalDocServer["ssid"].as<String>());
            NVS.setString("pass", globalDocServer["pass"].as<String>());
            ssid2 = globalDocServer["ssid"].as<String>();
            pass2 = globalDocServer["pass"].as<String>();
          } else if (type == "restart") {
            abort();
          } else if (type == "token") {
            Token = globalDocServer["token"].as<String>();
            NVS.setString("token", Token);
          }
        }

        globalDocServer.clear();
        break;
      }
    case WStype_DISCONNECTED:
    case WStype_CONNECTED:
    case WStype_BIN:
    case WStype_ERROR:
    case WStype_FRAGMENT_TEXT_START:
    case WStype_FRAGMENT_BIN_START:
    case WStype_FRAGMENT:
    case WStype_FRAGMENT_FIN:
    case WStype_PING:
    case WStype_PONG:
      break;
  }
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
  if (millis() - lastStatus > 1000) {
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

    String dataForMD5;
    serializeJson(globalDocStatus, dataForMD5);

    String md5Data = dataForMD5 + "-exptech-2023-11-01-" + Token;
    String calculatedMD5 = computeMD5(md5Data.c_str());

    globalDocStatus["md5"] = calculatedMD5;

    String finalStatusData;
    serializeJson(globalDocStatus, finalStatusData);

    webSocket.sendTXT(finalStatusData.c_str());
    backup_webSocket.sendTXT(finalStatusData.c_str());

    globalDocStatus.clear();
  }
}
