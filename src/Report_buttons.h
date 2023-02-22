#pragma once

#include "Arduino.h"
#include "Button.h"
#include "Fsm_button.h"

#define NB_KEYS 2

class KeyCode_Button: public Button{
private:
  uint8_t _keyCode;
public:
  KeyCode_Button (int pin);
  void setKeyCode(uint8_t newKeyCode);
  uint8_t getKeyCode();  
};

typedef struct {
  KeyCode_Button* btn;
  Fsm_Button* fsmBtn;
}T_ButtonCode;


class Report_buttons {
private:
  T_ButtonCode _keys[NB_KEYS];
public:
  Report_buttons();
  
  bool press(KeyCode_Button* key, uint8_t keyCode);
  bool press(Fsm_Button* fsmKey, uint8_t keyCode);
  
  bool release(KeyCode_Button* key);
  bool release(Fsm_Button* fsmKey);
  
  void release_keys();

  uint8_t get(uint8_t idx);
};
