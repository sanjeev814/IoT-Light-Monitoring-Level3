
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "upstartintern/sanjeev814/level3/light";

WiFiClient espClient;
PubSubClient mqtt(espClient);

const int LDR_PIN = 34;
const int LED_PIN = 18;

unsigned long lastReadTime = 0;
unsigned long lastReconnectTime = 0;

const unsigned long readInterval = 2000;
const unsigned long reconnectInterval = 5000;

struct Reading {
  int value;
  unsigned long time;
};

Reading bufferData[20];
int bufferCount = 0;

void saveReading(int value) {
  if (bufferCount < 20) {
    bufferData[bufferCount].value = value;
    bufferData[bufferCount].time = millis();
    bufferCount++;
    Serial.println("Reading saved in buffer");
  } else {
    for (int i = 1; i < 20; i++) {
      bufferData[i - 1] = bufferData[i];
    }
    bufferData[19].value = value;
    bufferData[19].time = millis();
  }
}

void flushBuffer() {
  while (mqtt.connected() && bufferCount > 0) {
    char message[120];

    snprintf(message, sizeof(message),
      "{\"light\":%d,\"time\":%lu}",
      bufferData[0].value,
      bufferData[0].time);

    if (mqtt.publish(mqtt_topic, message)) {
      Serial.print("Published: ");
      Serial.println(message);

      for (int i = 1; i < bufferCount; i++) {
        bufferData[i - 1] = bufferData[i];
      }
      bufferCount--;
    } else {
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  mqtt.setServer(mqtt_server, mqtt_port);

  WiFi.begin(ssid, password);
}

void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= readInterval) {
    lastReadTime = now;

    int lightValue = analogRead(LDR_PIN);

    digitalWrite(LED_PIN, lightValue < 2000 ? HIGH : LOW);

    Serial.print("Light Value: ");
    Serial.println(lightValue);

    saveReading(lightValue);
  }

  if (now - lastReconnectTime >= reconnectInterval) {
    lastReconnectTime = now;

    if (WiFi.status() != WL_CONNECTED) {
      WiFi.begin(ssid, password);
    } else if (!mqtt.connected()) {
      if (mqtt.connect("ESP32_Sanjeev_Level3")) {
        Serial.println("MQTT Connected!");
      } else {
        Serial.println("MQTT connection failed");
      }
    }
  }

  mqtt.loop();

  if (mqtt.connected()) {
    flushBuffer();
  }
}
