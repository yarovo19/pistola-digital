#include <BleMouse.h>

#define BUTTON_PIN_1 9
#define BUTTON_PIN_2 10
#define BUTTON_PIN_3 8

BleMouse bleMouse("ESP32 FastMouse", "Espressif", 100);

struct Button {
  uint8_t pin;
  uint8_t mouseButton;
  int lastState;          
  unsigned long lastChangeTime; 
  const char* name;
};

Button buttons[] = {
  {BUTTON_PIN_1, MOUSE_MIDDLE, HIGH, 0, "Izquierdo"},
  {BUTTON_PIN_2, MOUSE_RIGHT, HIGH, 0, "Derecho"},
  {BUTTON_PIN_3, MOUSE_LEFT, HIGH, 0, "Central"}
};

const uint8_t BUTTON_COUNT = sizeof(buttons) / sizeof(buttons[0]);


const unsigned long DEBOUNCE_LOCKOUT = 20; 

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }
  bleMouse.begin();
}

void handleButton(Button &btn) {
  int reading = digitalRead(btn.pin);

  if (reading != btn.lastState && (millis() - btn.lastChangeTime) > DEBOUNCE_LOCKOUT) {
    
    btn.lastChangeTime = millis();
    btn.lastState = reading;

   
    if (reading == LOW) {
      
      bleMouse.press(btn.mouseButton);
    } 
    else {
      bleMouse.release(btn.mouseButton);
    }
  }
}

void loop() {
  if (bleMouse.isConnected()) {
    for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
      handleButton(buttons[i]);
    }
  } 
  
}