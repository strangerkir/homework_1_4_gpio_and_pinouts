/*
 * Police lights simulation for ESP32 using Arduino framework.
 * Sets two GPIO pins as outputs and alternates them on and off to simulate police lights.
 */

#include <Arduino.h>

#define LED_PIN_1 16
#define LED_PIN_2 18
#define BUILTIN_BUTTON 0
#define EXTERNAL_BUTTON 17
#define SHORT_DELAY 500
#define LONG_DELAY 1500

void setup(void)
{ 
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  pinMode(BUILTIN_BUTTON, INPUT_PULLUP);
  pinMode(EXTERNAL_BUTTON, INPUT_PULLUP);
  Serial.begin(115200);
}

void doPhase0(void) {
  digitalWrite(LED_PIN_1, HIGH);
  digitalWrite(LED_PIN_2, LOW);
}

void doPhase1(void) {
  digitalWrite(LED_PIN_1, LOW);
  digitalWrite(LED_PIN_2, HIGH);
}


void loop(void)
{
  static uint16_t delay_ms = SHORT_DELAY;
  static bool phase = false;
  static uint32_t phase_changed_at = millis();

  if((millis() - phase_changed_at) >= delay_ms) {
    phase = !phase;
    phase_changed_at = millis();

    phase ? doPhase1() : doPhase0();
  }


  if(digitalRead(BUILTIN_BUTTON) == LOW) {
    Serial.println("Built-in button pressed. Setting delay to LONG_DELAY.");
    delay_ms = LONG_DELAY;
  }
  if(digitalRead(EXTERNAL_BUTTON) == LOW) {
    Serial.println("External button pressed. Setting delay to SHORT_DELAY.");
    delay_ms = SHORT_DELAY;
  }
}