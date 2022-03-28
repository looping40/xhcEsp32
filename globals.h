#ifndef globals_h
#define globals_h

#include <arduino.h>
#include <Button.h>
#include <MultiEncoder.h>

extern String COORD_SYS[9];
extern String AXIS[5];
extern float STEPS[7];

extern long deltaWheel;
extern long deltaEncLeft;
extern long deltaEncRight;

extern long oldWheelPos;
extern long oldEncLeft;
extern long oldEncRight;

extern Button btJaune; 
extern Button btBleu;
extern Button btVert;

extern Button btPad1;
extern Button btPad2;
extern Button btPad3;
extern Button btPad4;

extern Button btEncLeft;
extern Button btEncRight;
 
#define NB_AXIS 3

typedef struct {
  int feedOvr;
  int spindleOvr;
  int curAxis;
  int curStepSize;

  int home_axis;
  int curCoordSys;
  float offset[NB_AXIS];
}config;
extern config cfg;

enum en_button{
  en_Jaune,
  en_Bleu,
  en_Vert,
  en_Pad1,
  en_Pad2,
  en_Pad3,
  en_Pad4,
  en_EncLeft,
  en_EncRight
};

extern bool is_ready;

extern bool isBtReady[9];

extern uint8_t hidRcvData[60];

#endif
