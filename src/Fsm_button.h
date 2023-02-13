#pragma once

#include "Arduino.h"
#include "Fsm.h"

#define CDE_PUSH 0
#define CDE_RESET 1

class State_button: public State{
public:
    virtual void setKeyCode(uint8_t* value){};
};

class State_btn_init: public State_button{
};


class State_btn_pushed: public State_button{
};


class State_btn_released: public State_button{
private:
    uint8_t* _pValue;    
public:
    void on_enter();
    void setKeyCode(uint8_t* value);
};


class State_btn_done: public State_button{
};


//*********************************** Fsm_Button **************************//
class Fsm_Button: public Fsm{
private:
    uint8_t _keyCode;
public:
  Fsm_Button (State* initial_state); 
  void press(uint8_t value);
  uint8_t getKeyCode() {return _keyCode;};
  
  bool released();

  static void onKeyDone();
};
