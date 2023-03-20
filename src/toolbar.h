#pragma once

#include <Arduino.h>
#include <Fsm.h>
#include "globals.h"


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