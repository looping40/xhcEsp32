#pragma once

#include "Arduino.h"

class Report_buttons {
private:
  uint8_t idx = 0;
  uint8_t buff[2] = { 0 };
public:
  Report_buttons(); 
  bool press(uint8_t keyCode);
  bool release(uint8_t keyCode);
  uint8_t* get();
};
