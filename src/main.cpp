//libraries
#include <Arduino.h>
#include <pgmspace.h>
#include "esp_timer.h"

//General definitions
#define SAMPLE_RATE     22050
#define PWM_FREQUENCY   10000
#define PWM_RESOLUTION  8
#define AUDIO_VOLUME    20

// Your existing audio array
const uint8_t audioData[] PROGMEM = {
    128, 145, 162, 180, 195, 207, 215, 220,
    215, 207, 195, 180, 162, 145, 128, 110,
    93, 76, 60, 48, 40, 35, 40, 48,
    60, 76, 93, 110, 128
};
const size_t audioLength = sizeof(audioData);

// Pin definitions
#define AUDIO_PIN 2
#define BUTTON_PIN 9  // ESP32 onboard BOOT button

//Declared functions
void playAudio()
{
    const int64_t startTime = esp_timer_get_time();

    for (size_t i = 0; i < audioLength; i++)
    {
        // Read sample from flash
        uint8_t sample = pgm_read_byte(&audioData[i]);

        // Adjust volume
        int16_t output =
            128 + (((int16_t)sample - 128) * AUDIO_VOLUME) / 100;

        output = constrain(output, 0, 255);

        // Output PWM
        ledcWrite(AUDIO_PIN, output);

        // Maintain 22050 Hz sample rate
        const int64_t targetTime =
            startTime + ((int64_t)(i + 1) * 1000000LL) / SAMPLE_RATE;

        while (esp_timer_get_time() < targetTime)
        {
            // Wait for next sample
        }
    }

    // Return to silence
    //ledcWrite(AUDIO_PIN, 128);
}

void setup() {
    Serial.begin(115200);

    pinMode(AUDIO_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    ledcAttach(AUDIO_PIN, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcWrite(AUDIO_PIN, 128);
    Serial.println("Speaker prototype ready");
}

void loop() {

    // Button pressed = LOW
    if (digitalRead(BUTTON_PIN) == LOW) {
        //playAudio();

    } else {

        ledcWrite(AUDIO_PIN, 128);

    }

    delay(20); // Basic debounce
}
