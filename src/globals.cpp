#include "globals.h"

String COORD_SYS[9] = {"P1 G54", "P2 G55", "P3 G56", "P4 G57", "P5 G58", "P6 G59", "P7 G59.1", "P8 G59.2", "P9 G59.3"};
const String AXIS[5] = {"OFF", "X", "Y", "Z", "A"};
const float STEPS[7] = {0.0, 5.0, 1.0, 0.5, 0.1, 0.05, 0.01};

const stepIdx_t STEP_MULT[11] = { {.multiplier=0, .idx_image=0},
                                  {.multiplier=1, .idx_image=1},
                                  {.multiplier=5, .idx_image=0},
                                  {.multiplier=10, .idx_image=2},
                                  {.multiplier=20, .idx_image=0},
                                  {.multiplier=30, .idx_image=0},
                                  {.multiplier=40, .idx_image=0},
                                  {.multiplier=50, .idx_image=0},
                                  {.multiplier=100, .idx_image=3},
                                  {.multiplier=500, .idx_image=0},
                                  {.multiplier=1000, .idx_image=4}
                                };

const wheel_mode_t AXIS_CODE[7] = {wheel_mode_t::STATE_OFF, 
                                  wheel_mode_t::X_DIR,
                                  wheel_mode_t::Y_DIR,
                                  wheel_mode_t::Z_DIR,
                                  wheel_mode_t::ADJ_SPINDLE,
                                  wheel_mode_t::ADJ_FEED,
                                  wheel_mode_t::A_DIR
                                };

long deltaWheel = 0;
long deltaEncLeft = 0;
long deltaEncRight = 0;

long oldWheelPos  = 0;
long oldEncLeft  = 0;
long oldEncRight  = 0;


KeyCode_Button btBleu(16);
KeyCode_Button btJaune(15); 
KeyCode_Button btVert(14);
    
KeyCode_Button btPad1(1);
KeyCode_Button btPad2(2);
KeyCode_Button btPad3(3);
KeyCode_Button btPad4(4);

KeyCode_Button btEncLeft(18);
KeyCode_Button btEncRight(19);

Report_buttons report_btns;

Encoder encWheel(5,6);
Encoder encLeft(7,8);
Encoder encRight(9,10);

config cfg;

whb04_out_data out_report = { 0 };
whb0x_in_data in_report = { 0 };

USBHIDXHC04ESP32 Vendor(sizeof(whb0x_in_data));


