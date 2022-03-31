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


Button btBleu(16);
Button btJaune(15); 
Button btVert(14);
    
Button btPad1(18);
Button btPad2(5);//!
Button btPad3(20);
Button btPad4(19);

Button btEncLeft(6);
Button btEncRight(7);

/*
//Todo:
Encoder wheel(2,3);
Encoder encLeft(4,5);
Encoder encRight(8,9);*/

config cfg;

bool isBtReady[9] ={true, true, true, true, true, true, true, true, true};


//uint8_t hidRcvData[60];

struct whb04_out_data output_report = { 0 };
struct whb0x_in_data in_report = { /*.id = 0x04*/ };

volatile uint8_t day = 0;
int g_render_lcd = 0;

USBHIDXHC04ESP32 Vendor(5);
