#include <WiFi.h>
#include <PubSubClient.h> // WiFiClientSecure.h is no longer needed for port 1883

// WiFi 
const char *ssid = ""; 
const char *password = ""; 

// MQTT Broker
const char *mqtt_broker = "broker.emqx.io";
const char *topic = "test/esp32";
const char *mqtt_username = "emqx";
const char *mqtt_password = "public";
const int mqtt_port = 1883; // Standard unencrypted port

WiFiClient espClient; // Changed from WiFiClientSecure to WiFiClient
PubSubClient client(espClient);

unsigned long lastMsg = 0; // Timer for non-blocking delay

void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char) payload[i]);
  }
  Serial.println("\n----------------------");
}

void setup() {
  Serial.begin(115200);
  
  // Connecting to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  
  reconnect();
}

void reconnect() {
  while (!client.connected()) {
    String client_id = "esp32-client-" + String(WiFi.macAddress());
    Serial.printf("Connecting to MQTT broker as %s...\n", client_id.c_str());
    
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Connected!");
      // Subscribe here ONCE, not in the loop
      client.subscribe(topic); 
    } else {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void loop() {
  // Ensure the client stays connected
  if (!client.connected()) {
    reconnect();
  }
  
  // This processes incoming messages and keeps the connection alive
  client.loop(); 

  // Publish a message every 10 seconds without stopping the code
  unsigned long now = millis();
  if (now - lastMsg > 10000) {
    lastMsg = now;
    client.publish(topic, "Hi, I'm ESP32 ^^");
  }
}
