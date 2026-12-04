// Purpose of prototype: Test buzzer with ESP32 onboard BOOT button

#include <Arduino.h>

// Pin definitions
#define BUZZER_PIN 2
#define BUTTON_PIN 9  // ESP32 onboard BOOT button

void setup() {
    Serial.begin(115200);

    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    digitalWrite(BUZZER_PIN, LOW);

    //serial confirmation for debugging
    Serial.println("Buzzer prototype ready");
}

void loop() {

    // Button pressed = LOW
    if (digitalRead(BUTTON_PIN) == LOW) {

        digitalWrite(BUZZER_PIN, HIGH);
        Serial.println("Buzzer ON");

    } else {

        digitalWrite(BUZZER_PIN, LOW);

    }

    delay(20); // Basic debounce
}
