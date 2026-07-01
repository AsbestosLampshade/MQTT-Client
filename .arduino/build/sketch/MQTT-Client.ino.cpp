#include <Arduino.h>
#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ===== WIFI =====
const char* ssid = "Alf_internal";
const char* password = "12345678";

// ===== MQTT =====
const char* mqtt_server = "192.168.1.200";
const char* mqtt_user = "home";
const char* mqtt_pass = "palisseril";

// ===== RELAYS =====
#define NUM_DEVICES 3

const int relayPins[NUM_DEVICES] = {D1, D2, D5};
bool relayState[NUM_DEVICES] = {false, false, false};

// ===== DEVICE NAMES =====
const char* deviceNames[NUM_DEVICES] = {
  "light1",
  "light2",
  "plug1"
};

// ===== TOPICS =====
String cmdTopics[NUM_DEVICES];
String stateTopics[NUM_DEVICES];
String ackTopics[NUM_DEVICES];

WiFiClient espClient;
PubSubClient client(espClient);

// ===== APPLY =====
#line 36 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void applyRelay(int i, bool state);
#line 55 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void callback(char* topic, byte* payload, unsigned int length);
#line 101 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void setup_wifi();
#line 117 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void reconnect();
#line 143 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void setup();
#line 166 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void loop();
#line 36 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/MQTT-Client.ino"
void applyRelay(int i, bool state) {
  relayState[i] = state;

  digitalWrite(relayPins[i], state ? HIGH : LOW); // flip if active LOW

  Serial.print(deviceNames[i]);
  Serial.print(" -> ");
  Serial.println(state ? "ON" : "OFF");

  StaticJsonDocument<64> doc;
  doc["state"] = state ? "ON" : "OFF";

  char buffer[64];
  serializeJson(doc, buffer);

  client.publish(stateTopics[i].c_str(), buffer, true);
}

// ===== CALLBACK =====
void callback(char* topic, byte* payload, unsigned int length) {
  StaticJsonDocument<128> doc;

  if (deserializeJson(doc, payload, length)) {
    Serial.println("JSON error");
    return;
  }

  const char* id = doc["id"];
  const char* state = doc["state"];

  if (!id || !state) return;

  for (int i = 0; i < NUM_DEVICES; i++) {
    if (String(topic) == cmdTopics[i]) {

      bool success = false;

      if (strcmp(state, "ON") == 0) {
        applyRelay(i, true);
        success = true;
      } 
      else if (strcmp(state, "OFF") == 0) {
        applyRelay(i, false);
        success = true;
      }

      // ACK
      StaticJsonDocument<128> ackDoc;
      ackDoc["id"] = id;
      ackDoc["status"] = success ? "ok" : "error";

      char ackBuffer[128];
      serializeJson(ackDoc, ackBuffer);

      client.publish(ackTopics[i].c_str(), ackBuffer);

      Serial.print("ACK -> ");
      Serial.println(deviceNames[i]);

      break;
    }
  }
}

// ===== WIFI =====
void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println(WiFi.localIP());
}

// ===== MQTT =====
void reconnect() {
  while (!client.connected()) {
    Serial.print("MQTT connecting...");

    if (client.connect("esp8266-home", mqtt_user, mqtt_pass)) {
      Serial.println("connected");

      for (int i = 0; i < NUM_DEVICES; i++) {
        client.subscribe(cmdTopics[i].c_str());
      }

      Serial.println("Subscribed to all topics");

      for (int i = 0; i < NUM_DEVICES; i++) {
        applyRelay(i, relayState[i]);
      }

    } else {
      Serial.print("failed rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  // Init pins
  for (int i = 0; i < NUM_DEVICES; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], LOW);
  }

  // Build topics dynamically
  for (int i = 0; i < NUM_DEVICES; i++) {
    cmdTopics[i]   = "device/" + String(deviceNames[i]) + "/cmd";
    stateTopics[i] = "device/" + String(deviceNames[i]) + "/state";
    ackTopics[i]   = "device/" + String(deviceNames[i]) + "/ack";
  }

  setup_wifi();

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

// ===== LOOP =====
void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
