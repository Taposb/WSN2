#define TRIG_PIN 9     // Trig pin of ultrasonic sensor
#define ECHO_PIN 10    // Echo pin of ultrasonic sensor
#define BUZZER_PIN 8   // Buzzer connected to pin 8

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Ensure buzzer is off initially
}

void loop() {
  long duration;
  float distance;

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(20);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo response
  duration = pulseIn(ECHO_PIN, HIGH, 30000); // Timeout after 30ms
  if (duration == 0) {
    Serial.println("Out of range");
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  // Calculate distance in cm
  distance = (duration * 0.0343) / 2;

  // Print distance
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Trigger buzzer only if distance < 10 cm
  if (distance > 0 && distance < 20) {
    digitalWrite(BUZZER_PIN, HIGH); // ON
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // OFF
  }

  delay(500); // Wait before next reading
}
