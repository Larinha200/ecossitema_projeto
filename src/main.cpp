#include <WiFi.h>
#include <PubSubClient.h>

// ===== WIFI =====
const char* ssid = "IOT";
const char* password = "iotsenai502";

// ===== MQTT =====
const char* mqtt_server = "192.168.0.15"; // IP do broker

WiFiClient espClient;
PubSubClient client(espClient);

// ===== LED =====
const int led = 2;

// =====================================

void conectarWiFi() {

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

}

// =====================================

void callback(char* topic, byte* payload, unsigned int length) {

  String mensagem = "";

  for (int i = 0; i < length; i++) {
    mensagem += (char) payload[i];
  }

  // ===== LIGAR LED =====
  if (mensagem == "ON") {
    digitalWrite(led, HIGH);
  }

  // ===== DESLIGAR LED =====
  if (mensagem == "OFF") {
    digitalWrite(led, LOW);
  }

}

// =====================================

void reconnect() {

  while (!client.connected()) {

    if (client.connect("ESP32_CLIENT")) {

      // tópico MQTT
      client.subscribe("PROJ/ECOSSISTEMA");

    } else {

      delay(2000);

    }

  }

}

// =====================================

void setup() {

  pinMode(led, OUTPUT);

  Serial.begin(115200);

  conectarWiFi();

  client.setServer(mqtt_server, 1883);

  client.setCallback(callback);

}

// =====================================

void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

}