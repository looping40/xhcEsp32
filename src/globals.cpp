#include "globals.h"

const float STEPS[7] = {0.0, 5.0, 1.0, 0.5, 0.1, 0.05, 0.01};

const stepIdx_t STEP_MULT[11] = { {.multiplier=0,    .idx=0, .idx_image=-1},
                                  {.multiplier=1,    .idx=1, .idx_image=14},
                                  {.multiplier=5,    .idx=0, .idx_image=-1},
                                  {.multiplier=10,   .idx=2, .idx_image=15},
                                  {.multiplier=20,   .idx=0, .idx_image=-1},
                                  {.multiplier=30,   .idx=0, .idx_image=-1},
                                  {.multiplier=40,   .idx=0, .idx_image=-1},
                                  {.multiplier=50,   .idx=0, .idx_image=-1},
                                  {.multiplier=100,  .idx=3, .idx_image=16},
                                  {.multiplier=500,  .idx=0, .idx_image=-1},
                                  {.multiplier=1000, .idx=4, .idx_image=17}
                                };

const axisCode_t AXIS_CODE[7] = {{.wheel_mode=wheel_mode_t::STATE_OFF, .idx_image=9}, 
                                 {.wheel_mode=wheel_mode_t::X_DIR,     .idx_image=10},
                                 {.wheel_mode= wheel_mode_t::Y_DIR,    .idx_image=11},
                                 {.wheel_mode= wheel_mode_t::Z_DIR,    .idx_image=12},
                                 {.wheel_mode= wheel_mode_t::ADJ_SPINDLE, .idx_image=-1},
                                 {.wheel_mode= wheel_mode_t::ADJ_FEED, .idx_image=-1},
                                 {.wheel_mode= wheel_mode_t::A_DIR,    .idx_image=13}
                                };

long deltaEncLeft = 0;
long deltaEncRight = 0;

long oldEncLeft  = 0;
long oldEncRight  = 0;


KeyCode_Button btBleu(11);
KeyCode_Button btJaune(12); 
KeyCode_Button btVert(13);
    
KeyCode_Button btPad1(15);
KeyCode_Button btPad2(14);
KeyCode_Button btPad3(17);
KeyCode_Button btPad4(16);

KeyCode_Button btEncLeft(7);
KeyCode_Button btEncRight(8);

Report_buttons report_btns;

Encoder encWheel(3,4);
Encoder encLeft(5,6);
Encoder encRight(10,9);


void sendToScreen(String msg){
  Serial1.print(msg + char(0xFF) + char(0xFF) + char(0xFF));
}

