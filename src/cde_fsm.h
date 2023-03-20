#pragma once

#include <Arduino.h>


enum cde_fsm {CDE_MAIN, CDE_OVERRIDE_FEED, CDE_OVERRIDE_SPINDLE, CDE_HOME_AXIS, CDE_SET_ZERO_AXIS, CDE_GOTO_ZERO_AXIS, CDE_TB_IDLE, CDE_TB_0, CDE_TB_1, NO_CDE };

class Cde_fsm {
  public:
    cde_fsm get();
    void set(cde_fsm cde);
  private:
    cde_fsm cdes[NO_CDE];
    uint8_t setIdx = 0;
    uint8_t getIdx = 0;
};

extern Cde_fsm fsm_cde;