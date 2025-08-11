#include "DHT.h"

#define DHTPIN 2         // Pin where DHT11 is connected
#define DHTTYPE DHT11    // DHT 11
#define BUZZER_PIN 8     // Pin where the buzzer is connected

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Make sure buzzer is off initially
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print("°C, Humidity: ");
  Serial.print(hum);
  Serial.println("%");

  if (temp > 32) {
    digitalWrite(BUZZER_PIN, HIGH); // Turn buzzer ON
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Turn buzzer OFF
  }

  delay(500); // Delay before next reading
}
