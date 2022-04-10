#pragma once

#include <Arduino.h>
#include "Fsm.h"

/*
#define GOTO_MAIN 0
#define GOTO_OVERRIDE_FEED 1
#define GOTO_OVERRIDE_SPINDLE 2
#define GOTO_HOME_AXIS 3
#define GOTO_TOUCHOFF_AXIS 4*/

enum cde_fsm {CDE_MAIN, CDE_OVERRIDE_FEED, CDE_OVERRIDE_SPINDLE, CDE_HOME_AXIS, CDE_TOUCHOFF_AXIS, NO_CDE };


enum wheel_mode {
  STATE_OFF   = 0x00,  // off state
  X_DIR       = 0x11,  // X direction for hand-wheel
  Y_DIR       = 0x12,  // Y direction for hand-wheel
  Z_DIR       = 0x13,  // Z direction for hand-wheel
  ADJ_SPINDLE = 0x15,  // adjust Spindle speed
  ADJ_FEED    = 0x14,  // adjust Feedrate speed
  A_DIR       = 0x18,  // A direction for hand-wheel ( used X axis )
};

#ifdef toto
static const uint8_t kbd_key_codes[] = { 
  /* reset, stop, m1, m2 */
  0x17, 0x16,   0x0A,   0x0B,
  /*GoZero, s/p, rewind, Probe-Z */
  0x01, 0x02,   0x03,   0x04, 
  /* Spind, =1/2, =0, Safe-Z */
  0x0C, 0x06,   0x07,   0x08, 
  /* Home, Step+, MPG mode, M3 */ 
  0x09, 0x0E,   0x0D,   0x05,
  /* not used */
  0x00, 0x00,   0x00,   0x00,
};
#endif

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

//void sendToScreen(String msg);

class Fsm_xhc04: public Fsm{
public:
  Fsm_xhc04 (State* initial_state); 
  void update_screen();
};

class State_xhc04: public State{
public:
  virtual void update_screen();
};


//void (State_xhc04::*update_screen)(f) const = NULL;


class State_init: public State_xhc04{
public:
    void on_enter();
    void update_screen(){};
};


class State_main: public State_xhc04{
public:
    //State_main() : State(){};
    void on_enter();
    void on_state();
    void update_screen();
};


class State_override_feed: public State_xhc04{
public:
    //State_override_feed() : State(){};
    void on_enter();
    void on_state();
    void update_screen();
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


void xhc2string( uint16_t iint, uint16_t ifrac, char *o );

void update_screen();


/*PageMain::axis;
PageMain::stepSize;
PageMain::X;
PageMain::Y;
PageMain::Z;
PageMain::A;*/

void updateScreenAxis(uint8_t idxAxis);
void updateScreenStepSize(uint8_t idxStepSize);