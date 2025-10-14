int leds[] = {2, 3, 4, 5};  // LED pins

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);  // Set LED pins as output
  }
}

void loop() {
  // Forward chase: left to right
  for (int i = 0; i < 4; i++) {
    digitalWrite(leds[i], HIGH);  // Turn on current LED
    delay(1000);                   // Wait 200 ms
    digitalWrite(leds[i], LOW);   // Turn it off
  }

  // Backward chase: right to left
  for (int i = 3; i >= 0; i--) {
    digitalWrite(leds[i], HIGH);
    delay(1000);
    digitalWrite(leds[i], LOW);
  }
}
