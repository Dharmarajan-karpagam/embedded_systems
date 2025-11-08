#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h> // The MQTT library
#include <Adafruit_Sensor.h>
#include <DHT.h>
// --- Add this line ---
void setup_wifi();
// --- ---

// --- Your Wi-Fi Settings ---
const char* ssid = "MVL";
const char* password = "JaiShriRam2025$"; // Put your Wi-Fi password here
// ... rest of your code ...


// --- MQTT Broker Settings ---
// We use a free, public broker for this test
const char* mqtt_broker = "broker.hivemq.com";
const int mqtt_port = 1883;
// Define the "topics" we will publish to
const char* temp_topic = "esp32/temperature";
const char* hum_topic = "esp32/humidity";

// --- DHT Sensor Settings ---
#define DHTPIN 14       // Pin you connected to (using 14 as you found)
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// --- Initialize Clients ---
WiFiClient espClient;
PubSubClient client(espClient);

long lastMsg = 0;   // Timer for last message
char msg[50];       // Buffer for MQTT message

// --- Setup Function ---
void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi(); // Connect to Wi-Fi
  client.setServer(mqtt_broker, mqtt_port); // Set MQTT server
}

// --- Connect to Wi-Fi ---
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

// --- Reconnect to MQTT ---
void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

// --- Main Loop ---
void loop() {
  // Check if connected to MQTT
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); // Must be called regularly

  // We'll send new data every 10 seconds
  long now = millis();
  if (now - lastMsg > 10000) {
    lastMsg = now;

    // Read sensor data
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    // Check if read failed
    if (isnan(h) || isnan(t)) {
      Serial.println("Failed to read from DHT sensor!");
      return;
    }

    // --- Publish Temperature ---
    snprintf(msg, 50, "%.2f", t); // Convert float to string
    Serial.print("Publishing to topic: ");
    Serial.println(temp_topic);
    Serial.println(msg);
    client.publish(temp_topic, msg); // Publish

    // --- Publish Humidity ---
    snprintf(msg, 50, "%.2f", h); // Convert float to string
    Serial.print("Publishing to topic: ");
    Serial.println(hum_topic);
    Serial.println(msg);
    client.publish(hum_topic, msg); // Publish
  }
}