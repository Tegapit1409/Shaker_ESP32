#include <Arduino.h>

// Rotary Encoder Pins
constexpr int PIN_CLK = 33;
constexpr int PIN_DT  = 32;
constexpr int PIN_SW  = 25;

int counter = 0;

int lastCLK;
unsigned long lastButtonPress = 0;

void setup() {
  pinMode(PIN_CLK, INPUT_PULLUP);
  pinMode(PIN_DT, INPUT_PULLUP);
  pinMode(PIN_SW, INPUT_PULLUP);

  Serial.begin(115200);

  lastCLK = digitalRead(PIN_CLK);
}

void loop() {
  // ---- ROTATION ----
  int currentCLK = digitalRead(PIN_CLK);

  if (currentCLK != lastCLK) {
    if (digitalRead(PIN_DT) != currentCLK) {
      counter++;   // clockwise
    } else {
      counter--;   // counter-clockwise
    }

    Serial.print("Counter: ");
    Serial.println(counter);
  }

  lastCLK = currentCLK;

  // ---- BUTTON ----
  if (digitalRead(PIN_SW) == HIGH) {
    if (millis() - lastButtonPress > 300) { // debounce
      Serial.println("Button pressed");
      lastButtonPress = millis();
    }
  }
}
