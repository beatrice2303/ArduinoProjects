int soundSensorPin = 2;
int ledPin = 13;
bool ledState = false;
int previousSensorState = LOW;

void setup() {
  pinMode(soundSensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int currentSensorState = digitalRead(soundSensorPin);

  // Detect a rising edge: LOW → HIGH
  if (currentSensorState == HIGH && previousSensorState == LOW) {
    ledState = !ledState; // Toggle LED
    digitalWrite(ledPin, ledState);
    Serial.println("Clap detected!");
    delay(300); // Debounce delay
  }

  previousSensorState = currentSensorState;
}
