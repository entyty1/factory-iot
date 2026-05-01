#include <Arduino.h>

// =====================================================================
// ESP32 Pult -> Node-RED -> Factory I/O
// Для Wokwi VS Code + PlatformIO
//
// Кнопка Start (D18) -> {"command":"START"} -> Coil 13 = true
// Кнопка Stop  (D19) -> {"command":"STOP"}  -> Coil 13 = false
// =====================================================================

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// --- Wi-Fi (виртуальный AP Wokwi) ---
const char* WIFI_SSID     = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// --- MQTT ---
// host.wokwi.internal - адрес вашего ПК изнутри Wokwi-симулятора
const char* MQTT_BROKER = "host.wokwi.internal";
const int   MQTT_PORT   = 1883;
const char* MQTT_CLIENT_ID = "esp32-pult-entyty1";

const char* TOPIC_COMMAND = "factory/machine/command";

const int PIN_BTN_START = 18;
const int PIN_BTN_STOP  = 19;

WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long lastPressStart = 0;
unsigned long lastPressStop  = 0;
const unsigned long DEBOUNCE_MS = 300;

void connectWiFi() {
  Serial.printf("Connecting to %s ", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.printf("\nWi-Fi OK, IP=%s\n", WiFi.localIP().toString().c_str());
}

void connectMqtt() {
  while (!mqtt.connected()) {
    Serial.printf("MQTT %s:%d ... ", MQTT_BROKER, MQTT_PORT);
    if (mqtt.connect(MQTT_CLIENT_ID)) {
      Serial.println("OK");
    } else {
      Serial.printf("fail rc=%d, retry 3s\n", mqtt.state());
      delay(3000);
    }
  }
}

void publishCommand(const char* cmd) {
  char payload[64];
  snprintf(payload, sizeof(payload), "{\"command\":\"%s\"}", cmd);
  bool ok = mqtt.publish(TOPIC_COMMAND, payload);
  Serial.printf(">>> %s -> %s [%s]\n", TOPIC_COMMAND, payload, ok ? "OK" : "FAIL");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== ESP32 Factory Pult ===");

  pinMode(PIN_BTN_START, INPUT_PULLUP);
  pinMode(PIN_BTN_STOP,  INPUT_PULLUP);

  connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  connectMqtt();
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  unsigned long now = millis();

  if (digitalRead(PIN_BTN_START) == LOW && now - lastPressStart > DEBOUNCE_MS) {
    lastPressStart = now;
    publishCommand("START3");
  }

  if (digitalRead(PIN_BTN_STOP) == LOW && now - lastPressStop > DEBOUNCE_MS) {
    lastPressStop = now;
    publishCommand("STOP3");
  }
}