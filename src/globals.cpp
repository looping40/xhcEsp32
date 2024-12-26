#include "globals.h"


const stepIdx_t STEP_MULT[11] = {
  {.multiplier=0,    .idx=0, .idx_image=-1},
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

const axisCode_t AXIS_CODE[7] = {
  {.wheel_mode=wheel_mode_en::STATE_OFF, .idx_image=9}, 
  {.wheel_mode=wheel_mode_en::X_DIR,     .idx_image=10},
  {.wheel_mode= wheel_mode_en::Y_DIR,    .idx_image=11},
  {.wheel_mode= wheel_mode_en::Z_DIR,    .idx_image=12},
  {.wheel_mode= wheel_mode_en::ADJ_SPINDLE, .idx_image=-1},
  {.wheel_mode= wheel_mode_en::ADJ_FEED, .idx_image=-1},
  {.wheel_mode= wheel_mode_en::A_DIR,    .idx_image=13}
};

long deltaEncLeft = 0;
long deltaEncRight = 0;

long oldEncLeft  = 0;
long oldEncRight  = 0;

/*
KeyCode_Button btBleu(36);
KeyCode_Button btJaune(37); 
KeyCode_Button btVert(38);
    
KeyCode_Button btPad1(39);
KeyCode_Button btPad2(40);
KeyCode_Button btPad3(41);
KeyCode_Button btPad4(42);

KeyCode_Button btEncLeft(9);
KeyCode_Button btEncRight(10);

KeyCode_Button btEstop(35);

Encoder encWheel(3,4);
Encoder encLeft(5,6);
Encoder encRight(10,9);*/

Report_buttons report_btns;

#ifdef ESP32_S2
Encoder encLeft(4,3);
Encoder encRight(5,6);
Encoder encWheel (7,8);

KeyCode_Button btEncLeft(9);
KeyCode_Button btEncRight(10);

KeyCode_Button btVert(36);
KeyCode_Button btJaune(37); 
KeyCode_Button btBleu(38);

KeyCode_Button btPad1(39);
KeyCode_Button btPad2(40); 
KeyCode_Button btPad3(41);
KeyCode_Button btPad4(42);

KeyCode_Button btEstop(35);
#endif

#ifdef ESP32_S3
Encoder encLeft(6,7);
Encoder encRight(15,16);
Encoder encWheel (17,18);

KeyCode_Button btEncLeft(8);
KeyCode_Button btEncRight(3);

KeyCode_Button btBleu(36);
KeyCode_Button btJaune(35); 
KeyCode_Button btVert(0);

KeyCode_Button btPad1(37);
KeyCode_Button btPad2(38); 
KeyCode_Button btPad3(39);
KeyCode_Button btPad4(40);

KeyCode_Button btEstop(45);
#endif


void sendToScreen(String msg){
  Serial1.print(msg + char(0xFF) + char(0xFF) + char(0xFF));
}

