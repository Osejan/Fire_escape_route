#define BLYNK_TEMPLATE_ID "TMPL3lJo85U3y"
#define BLYNK_TEMPLATE_NAME "galway"
#define BLYNK_AUTH_TOKEN "hOLXbDCXf5FEBs6yaaQe3eAl-a78clEB"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WiFi Credentials
char ssid[] = "Osejan";
char pass[] = "";

// Flame sensors
#define FLAME_SENSOR1 34  // 3-pin sensor (digital)
#define FLAME_SENSOR2 35  // 4-pin sensor (digital)

// DHT11
#define DHTPIN 27
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Relay
#define RELAY_PIN 25

// Blynk Virtual Pins
#define VP_FLAME1 V0
#define VP_FLAME2 V1
#define VP_TEMP   V2
#define VP_HUM    V3
#define VP_ALERT  V4

void setup() {
  Serial.begin(115200);

  // Setup sensors
  pinMode(FLAME_SENSOR1, INPUT);
  pinMode(FLAME_SENSOR2, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Turn off relay initially
  dht.begin();

  // Connect to Wi-Fi and Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  // Read flame sensor values
  int flame1 = digitalRead(FLAME_SENSOR1);
  int flame2 = digitalRead(FLAME_SENSOR2);

  // Read DHT11 values
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Print to Serial Monitor
  Serial.print("Sensor1 = ");
  Serial.print(flame1 == LOW ? "🔥 Flame Detected" : "✅ No Flame");
  Serial.print(" | Sensor2 = ");
  Serial.print(flame2 == HIGH ? "🔥 Flame Detected" : "✅ No Flame");
  Serial.print(" | Temp: ");
  Serial.print(temp);
  Serial.print("°C | Humidity: ");
  Serial.print(hum);
  Serial.println("%");

  // Send data to Blynk
  Blynk.virtualWrite(VP_FLAME1, flame1 == LOW ? 1 : 0);
  Blynk.virtualWrite(VP_FLAME2, flame2 == HIGH ? 1 : 0);
  Blynk.virtualWrite(VP_TEMP, temp);
  Blynk.virtualWrite(VP_HUM, hum);

  // Alert system via relay
  if (flame1 == LOW || flame2 == HIGH) {
    digitalWrite(RELAY_PIN, HIGH); // Turn ON relay
    Blynk.virtualWrite(VP_ALERT, 1);
  } else {
    digitalWrite(RELAY_PIN, LOW); // Turn OFF relay
    Blynk.virtualWrite(VP_ALERT, 0);
  }

  delay(1000);
}
