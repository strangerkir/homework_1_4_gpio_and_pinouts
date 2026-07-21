/*
 * Police lights simulation for ESP32 using the Arduino framework.
 * Controls two LEDs on GPIO's, and alternates them to simulate police
 * lights. A built-in button and an external button
 * switch the blink rate between slow and fast. Simple
 * debouncing is implemented for both buttons.
 */

#include <Arduino.h>

#define LED_PIN_1 16
#define LED_PIN_2 18
#define BUILTIN_BUTTON 0
#define EXTERNAL_BUTTON 17
#define SHORT_DELAY 500UL
#define LONG_DELAY 1500UL
#define DEBOUNCE_DELAY 50UL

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


void  debounce(uint8_t pin, unsigned long delay_ms) {
  unsigned long start_time = millis();
  bool button_state = digitalRead(pin);
  while (millis() - start_time < delay_ms) {
    if(digitalRead(pin) != button_state) {
      Serial.println("Debouncing button press...");
      start_time = millis(); // Reset the timer if the button state changes
      button_state = digitalRead(pin);
    }
  }
}

bool isButtonPressed(uint8_t button_pin) {
  if(digitalRead(button_pin) == LOW) {
    debounce(button_pin, DEBOUNCE_DELAY);
    if(digitalRead(button_pin) == LOW) {
      return true;
    }
  }
  return false;
}

void loop(void)
{
  static unsigned long delay_ms = SHORT_DELAY;
  static bool phase = false;
  static unsigned long phase_changed_at = millis();

  if((millis() - phase_changed_at) >= delay_ms) {
    phase = !phase;
    phase_changed_at = millis();

    phase ? doPhase1() : doPhase0();
  }


  if(isButtonPressed(BUILTIN_BUTTON)) {
      Serial.println("Built-in button pressed. Setting delay to LONG_DELAY.");
      delay_ms = LONG_DELAY;
    }
    

  if(isButtonPressed(EXTERNAL_BUTTON)) {
      Serial.println("External button pressed. Setting delay to SHORT_DELAY.");
      delay_ms = SHORT_DELAY;
  }

}