#pragma once

#include <Arduino.h>
#include "Fsm.h"
#include "globals.h"


enum cde_fsm {CDE_MAIN, CDE_OVERRIDE_FEED, CDE_OVERRIDE_SPINDLE, CDE_HOME_AXIS, CDE_ZERO_AXIS, NO_CDE };

void fsm_init();
void fsm_task();


class Cde_fsm {  
  public:
    cde_fsm get();
    void set(cde_fsm cde);
  private:
    cde_fsm cdes[NO_CDE];
    uint8_t setIdx = 0;
    uint8_t getIdx = 0;
};


class Fsm_xhc04: public Fsm{
private:
  void update_screen();
public:
  Fsm_xhc04 (State* initial_state); 
  void run_machine();
};

class State_xhc04: public State{
public:
  virtual void update_screen(){};
};


class State_init: public State_xhc04{
public:
    void on_enter();
};


class State_main: public State_xhc04{
private:
  uint8_t idxTargetStepMult;
  uint8_t getNextIdxStepMult(uint8_t curIdx, int8_t delta);
  uint8_t getNextIdxAxis(uint8_t curIdx, int8_t delta);
public:
    void on_enter();
    void on_state();
    void update_screen();
};


class State_override_feed: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void on_exit();
    void update_screen();
private:
  wheel_mode_t savedCurAxisWheelMode;
  uint8_t savedCurIdxStepMult;
};

class State_override_spindle: public State_xhc04{
public:
    void on_enter();
    void on_state();
    void on_exit();
    void update_screen();
private:
  wheel_mode_t savedCurAxisWheelMode;
  uint8_t savedCurIdxStepMult;
};


class State_home_axis: public State_xhc04{
private:
  int8_t idxCurAxis;
public:
    void on_enter();
    void on_state();
    void update_screen();
};


class State_touchOff_axis: public State_xhc04{
private:
  int8_t idxCurAxis;
public:
    void on_enter();
    void on_state();
    void update_screen();
};



/*PageMain::axis;
PageMain::stepSize;
PageMain::X;
PageMain::Y;
PageMain::Z;
PageMain::A;*/

