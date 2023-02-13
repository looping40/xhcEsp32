#include "globals.h"

String COORD_SYS[9] = {"P1 G54", "P2 G55", "P3 G56", "P4 G57", "P5 G58", "P6 G59", "P7 G59.1", "P8 G59.2", "P9 G59.3"};
String AXIS[5] = {"OFF", "X", "Y", "Z", "A"};
float STEPS[7] = {0.0, 5.0, 1.0, 0.5, 0.1, 0.05, 0.01};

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

Button btEncLeft(18);
Button btEncRight(19);

Report_buttons report_btns;

Encoder encWheel(5,6);
Encoder encLeft(7,8);
Encoder encRight(9,10);

config cfg;

struct whb04_out_data output_report = { 0 };
struct whb0x_in_data in_report = { .id = MY_REPORTID_IN };

USBHIDXHC04ESP32 Vendor(sizeof(whb0x_in_data));


