#pragma once

#include <Arduino.h>
#include <Fsm.h>
#include "globals.h"


void fsm_task();

void setCommState(bool newCommState);

class Fsm_xhc04: public Fsm{
private:
  void update_screen();
public:
  Fsm_xhc04 (State* initial_state);
  void run_machine();
};

class State_xhc04: public State{
private:
  uint8_t idxTargetStepMult;
protected:
  uint8_t getIdxTargetStepMult(){return idxTargetStepMult;};
  void setIdxTargetStepMult(uint8_t newIxd){idxTargetStepMult = newIxd;};
  uint8_t getNextIdxStepMult(uint8_t curIdx, int8_t delta);
  uint8_t getNextIdxAxis(uint8_t curIdx, int8_t delta);
public:
  virtual void update_screen(){};
};


class State_init: public State_xhc04{
public:
    void on_enter();
};


class State_main: public State_xhc04{
private:
  uint8_t curToolbar = 0;
public:
  void on_enter();
  void on_state();
  void on_exit();
  void update_screen();
  void setCommState(bool isCommOk);
};


class State_override_feed: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void on_exit();
    void update_screen();
private:
  wheel_mode_en savedCurAxisWheelMode;
  uint8_t savedCurIdxStepMult;
};


class State_override_spindle: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void on_exit();
    void update_screen();
private:
  wheel_mode_en savedCurAxisWheelMode;
  uint8_t savedCurIdxStepMult;
};


class State_home_axis: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void update_screen();
};


class State_setZero_axis: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void update_screen();
};


class State_gotoZero_axis: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void update_screen();
};

extern State_main state_main;
