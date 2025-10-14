const int flameSens = A0;     // Flame sensor to A0
const int led = 8;            // LED connected to pin 8
int flameVal;                 // Variable to hold sensor reading

void setup() {
  Serial.begin(9600);         // Begin serial communication
  pinMode(led, OUTPUT);       // Set LED pin as OUTPUT
  pinMode(flameSens, INPUT);  // Set flame sensor as INPUT
}

void loop() {
  flameVal = analogRead(flameSens);  // Read flame sensor value

  if (flameVal < 1023) {             // Flame detected (value dropped)
    digitalWrite(led, HIGH);         // Turn on LED (alert)
    delay(200);
    digitalWrite(led, LOW);          // Blink LED
    delay(200);
  } else {
    digitalWrite(led, LOW);          // No flame detected, LED off
  }

  Serial.println(flameVal);          // Print sensor reading
}
