#include <LedControl.h>

// LedControl(DIN, CLK, CS, number of matrices)
LedControl lc = LedControl(12, 11, 10, 1);

// Heart pattern, one byte per row
byte heart[8] = {
  B00000000,
  B01100110,
  B11111111,
  B11111111,
  B11111111,
  B01111110,
  B00111100,
  B00011000
};

void setup() {
  Serial.begin(9600);
  lc.shutdown(0, false);   // wake up the MAX7219
  lc.setIntensity(0, 4);   // brightness 0-15 (keep low to limit current)
  lc.clearDisplay(0);
  Serial.println(F("Matrix initialised"));

  // Test 1: all LEDs on
  for (int r = 0; r < 8; r++) lc.setRow(0, r, B11111111);
  Serial.println(F("Test 1: all LEDs ON"));
  delay(1500);
  lc.clearDisplay(0);

  // Test 2: light each LED one by one
  Serial.println(F("Test 2: LED scan"));
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      lc.setLed(0, r, c, true);
      delay(40);
    }
  }
  lc.clearDisplay(0);

  // Test 3: show a pattern
  Serial.println(F("Test 3: heart pattern"));
  for (int r = 0; r < 8; r++) lc.setRow(0, r, heart[r]);
  Serial.println(F("All tests passed"));
}

void loop() {
  // Blink the heart by changing brightness
  for (int b = 0; b <= 15; b++) { lc.setIntensity(0, b); delay(60); }
  for (int b = 15; b >= 0; b--) { lc.setIntensity(0, b); delay(60); }
}