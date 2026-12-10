#include <Arduino.h>

const int BUTTON_PIN = 9;
const int SPEAKER_PIN = 2;

void setup() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(SPEAKER_PIN, OUTPUT);
}

void loop() {
    if (digitalRead(BUTTON_PIN) == LOW) {
    // "Ding" (F#5)
    tone(SPEAKER_PIN, 740, 400);
    delay(450);

    // "Dong" (D5)
    tone(SPEAKER_PIN, 587, 600);
    delay(650);

    noTone(SPEAKER_PIN);
  }
}
