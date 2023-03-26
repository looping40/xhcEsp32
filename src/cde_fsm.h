#pragma once

#include <Arduino.h>


enum cdeFsm_en {CDE_MAIN, CDE_OVERRIDE_FEED, CDE_OVERRIDE_SPINDLE, CDE_HOME_AXIS, CDE_SET_ZERO_AXIS, CDE_GOTO_ZERO_AXIS, CDE_TB_IDLE, CDE_TB_0, CDE_TB_1, CDE_NONE };

class Cde_fsm {
  public:
    cdeFsm_en get();
    void set(cdeFsm_en cde);
  private:
    cdeFsm_en cdes[CDE_NONE];
    uint8_t setIdx = 0;
    uint8_t getIdx = 0;
};

extern Cde_fsm fsm_cde;