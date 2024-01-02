#include "WiFiManager.h"

void connectToWiFi() {
  const char* ssids[] = { ssid1, ssid2.c_str() };
  const char* passwords[] = { pass1, pass2.c_str() };

  for (int attempt = 0; attempt < 2; attempt++) {
    if (WiFi.status() != WL_CONNECTED || WiFi.SSID() != String(ssids[attempt])) {
      WiFi.disconnect();
      delay(100);
      WiFi.begin(ssids[attempt], passwords[attempt]);
#ifdef DEBUG
      Serial.println("Trying to connect to " + String(ssids[attempt]));
#endif

      unsigned long startTime = millis();
      while (WiFi.status() != WL_CONNECTED && millis() - startTime < 10000) {
        esp_task_wdt_reset();
        delay(100);
      }

      if (WiFi.status() == WL_CONNECTED) {
#ifdef DEBUG
        Serial.println("Connected to " + String(WiFi.SSID()));
#endif
        needReconnect = false;
        return;
      }
    }
  }
#ifdef DEBUG
  Serial.println("Failed to connect to both networks.");
#endif
}

void WiFiEvent(WiFiEvent_t event) {
  switch (event) {
    case SYSTEM_EVENT_STA_GOT_IP:
      digitalWrite(LED_BUILTIN, LOW);
#ifdef DEBUG
      Serial.println("Connected to Wi-Fi, IP address: " + WiFi.localIP().toString());
#endif
      break;
    case SYSTEM_EVENT_STA_DISCONNECTED:
      digitalWrite(LED_BUILTIN, HIGH);
#ifdef DEBUG
      Serial.println("Disconnected from Wi-Fi!");
#endif
      needReconnect = true;
      break;
    default:
      break;
  }
}