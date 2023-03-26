#pragma once

#include <Arduino.h>
#include <Fsm.h>
#include "globals.h"

typedef struct {
    KeyCode_Button* btn;
    int8_t idx_image;
    cdeFsm_en fsm_cde;
    buttonCode_en keyCode;
}toolbarItem_t;

typedef toolbarItem_t toolbar4[4];

class Fsm_toolbar: public Fsm{
public:
  Fsm_toolbar (State* initial_state);
};


class State_toolbar_init: public State{
public:
  void on_enter();
};


class State_toolbar_idle: public State{
public:
  void on_enter();
};


class State_toolbar_btn: public State{
protected: 
  void manage_buttons(toolbar4* aToolbar);
};


class State_toolbar_0: public State_toolbar_btn{
private:
  toolbarItem_t toolbar[4] = {
    {.btn=&btPad1, .idx_image=6,  .fsm_cde=cdeFsm_en::CDE_NONE, .keyCode=buttonCode_en::BUTTON_START_PAUSE},
    {.btn=&btPad2, .idx_image=8,  .fsm_cde=cdeFsm_en::CDE_NONE, .keyCode=buttonCode_en::BUTTON_STOP},
    {.btn=&btPad3, .idx_image=5,  .fsm_cde=cdeFsm_en::CDE_GOTO_ZERO_AXIS, .keyCode=buttonCode_en::BUTTON_NOT_USED},
    {.btn=&btPad4, .idx_image=19, .fsm_cde=cdeFsm_en::CDE_NONE, .keyCode=buttonCode_en::BUTTON_HALF}
  };
public:
  void on_enter();
  void on_state();
};


class State_toolbar_1: public State_toolbar_btn{
private:
  toolbarItem_t toolbar[4] = {
    {.btn=&btPad1, .idx_image=4,  .fsm_cde=cdeFsm_en::CDE_HOME_AXIS, .keyCode=buttonCode_en::BUTTON_NOT_USED},
    {.btn=&btPad2, .idx_image=20, .fsm_cde=cdeFsm_en::CDE_SET_ZERO_AXIS, .keyCode=buttonCode_en::BUTTON_NOT_USED},
    {.btn=&btPad3, .idx_image=21, .fsm_cde=cdeFsm_en::CDE_NONE, .keyCode=buttonCode_en::BUTTON_NOT_USED},
    {.btn=&btPad4, .idx_image=21, .fsm_cde=cdeFsm_en::CDE_NONE, .keyCode=buttonCode_en::BUTTON_NOT_USED}
  };
public:
  void on_enter();
  void on_state();
};

extern Fsm_toolbar fsmToolbar;