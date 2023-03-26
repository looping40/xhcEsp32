#pragma once

#include <Arduino.h>
#include <Fsm.h>
#include "globals.h"

typedef struct {
    int8_t idx_image;
    cde_fsm fsm_cde;
    int8_t button;
}toolbarItem_t;
extern const toolbarItem_t toolbar_0[4];
extern const toolbarItem_t toolbar_1[4];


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


class State_toolbar_0: public State{
public:
  void on_enter();
  void on_state();
  //void update_toolbar();
};


class State_toolbar_1: public State{
public:
  void on_enter();
  void on_state();
  //void update_toolbar();
};

extern Fsm_toolbar fsmToolbar;