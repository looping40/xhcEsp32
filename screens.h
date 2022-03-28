#ifndef screens_h
#define screens_h

#include <Arduino.h>
#include "Fsm.h"

/*
#define GOTO_MAIN 0
#define GOTO_OVERRIDE_FEED 1
#define GOTO_OVERRIDE_SPINDLE 2
#define GOTO_HOME_AXIS 3
#define GOTO_TOUCHOFF_AXIS 4*/

enum cde_fsm {CDE_MAIN, CDE_OVERRIDE_FEED, CDE_OVERRIDE_SPINDLE, CDE_HOME_AXIS, CDE_TOUCHOFF_AXIS, NO_CDE };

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


#define MAX_CUR_AXIS 12
#define MAX_CUR_STEP 24
#define MAX_CUR_COORD 8

extern long deltaWheel;

void sendToScreen(String msg);


class State_init: public State{
public:
    void on_enter();
};


class State_main: public State{
public:
    //State_main() : State(){};
    void on_enter();
    void on_state();
};


class State_override_feed: public State{
public:
    State_override_feed() : State(){};
    void on_enter();
    void on_state();
};

class State_override_spindle: public State{
public:
    State_override_spindle() : State(){};
    void on_enter();
    void on_state();
};


class State_home_axis: public State{
public:
    State_home_axis() : State(){};
    void on_enter();
    void on_state();
};


class State_touchOff_axis: public State{
public:
    State_touchOff_axis() : State(){};
    void on_enter();
    void on_state();
};



#endif
