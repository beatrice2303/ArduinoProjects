int row[8] = {2, 3, 4, 5, 6, 7, 8, 9};     // Arduino pins → rows
int col[8] = {10, 11, 12, 13, A0, A1, A2, A3}; // Arduino pins → columns

// Letter P pattern
byte P[8] = {
  B11111100,
  B10000100,
  B10000100,
  B11111100,
  B10000000,
  B10000000,
  B10000000,
  B10000000
};

// Letter D pattern
byte D[8] = {
  B11111000,
  B10000100,
  B10000100,
  B10000100,
  B10000100,
  B10000100,
  B11111000,
  B00000000
};

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(row[i], OUTPUT);
    pinMode(col[i], OUTPUT);
    digitalWrite(row[i], HIGH);  // turn rows off initially
    digitalWrite(col[i], LOW);   // turn columns off initially
  }
}

void loop() {
  // Show "P"
  for (int i = 0; i < 200; i++) {
    displayLetter(P);
  }
  delay(500);

  // Show "D"
  for (int i = 0; i < 200; i++) {
    displayLetter(D);
  }
  delay(500);
}

void displayLetter(byte letter[8]) {
  for (int r = 0; r < 8; r++) {
    digitalWrite(row[r], LOW);  // activate this row

    for (int c = 0; c < 8; c++) {
      if (bitRead(letter[r], 7 - c)) {
        digitalWrite(col[c], HIGH);  // turn LED ON
      } else {
        digitalWrite(col[c], LOW);   // turn LED OFF
      }
    }

    delayMicroseconds(500);        // persistence for vision
    digitalWrite(row[r], HIGH);    // deactivate row
  }
}
