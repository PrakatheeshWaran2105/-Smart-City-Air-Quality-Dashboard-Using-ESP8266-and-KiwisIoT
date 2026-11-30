
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "wifi name";
const char* pass = "wifi password";

// KiwisIoT Topic ID
const char* topic = "dash_ID";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// Sensor pins
#define MQ135_PIN A0
#define DHT_PIN D4
#define DHT_TYPE DHT11

// LED and Buzzer pins
#define RED_LED D5
#define GREEN_LED D6
#define BUZZER D7

// Initialize DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// Air quality threshold
int pollutionThreshold = 600;

// Timing
unsigned long lastReadTime = 0;
const unsigned long readInterval = 5000;

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();

  Serial.println();
  Serial.println("Smart City Air Quality Dashboard Started");

  kiwisiot.begin();
}

void loop() {
  kiwisiot.run();

  if (millis() - lastReadTime >= readInterval) {
    lastReadTime = millis();

    int airValue = analogRead(MQ135_PIN);
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    Serial.println("============================");
    Serial.print("Air Quality Sensor: ");
    Serial.println(airValue);

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("DHT11 reading failed!");
      return;
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // Pollution alert
    if (airValue >= pollutionThreshold) {
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER, HIGH);

      Serial.println("Status: Pollution Alert");
    }
    else {
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(BUZZER, LOW);

      Serial.println("Status: Normal");
    }

    // Send data to KiwisIoT
    kiwisiot.send("0", airValue);
    kiwisiot.send("1", temperature);
    kiwisiot.send("2", humidity);
  }
}
