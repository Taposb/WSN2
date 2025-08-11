// MQ-2 Smoke/Gas Detector (Simple)
// MQ-2 A0 -> Arduino A0
// Buzzer + -> D8
// LED + -> D7 (through 220Ω resistor)

const int mq2Pin = A0;
const int buzzerPin = 8;
const int ledPin = 7;

int threshold = 200; // change after testing

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int sensorValue = analogRead(mq2Pin);
  Serial.print("Gas/Smoke Value: ");
  Serial.println(sensorValue);

  if (sensorValue > threshold) {
    digitalWrite(buzzerPin, HIGH); // buzzer on
    digitalWrite(ledPin, HIGH);    // LED on
  } else {
    digitalWrite(buzzerPin, LOW);  // buzzer off
    digitalWrite(ledPin, LOW);     // LED off
  }

  delay(200); // read every 200 ms
}
