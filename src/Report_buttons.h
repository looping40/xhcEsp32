#pragma once

#include "Arduino.h"
#include "Button.h"

#define NB_KEYS 2

typedef struct {
  Button* btn;
  uint8_t keyCode;
}T_ButtonCode;


class Report_buttons {
private:
  T_ButtonCode _keys[NB_KEYS];
public:
  Report_buttons(); 
  bool press(T_ButtonCode key);
  bool release(T_ButtonCode* key);  
  void release_keys();

  uint8_t getKeyCode(uint8_t idx);
};
