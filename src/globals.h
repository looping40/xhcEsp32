#ifndef globals_h
#define globals_h

#include <Arduino.h>
#include <Button.h>
#include <Encoder.h>
#include "USBHID_HXC04.h"
#include "Report_buttons.h"

extern const float STEPS[7];

extern long deltaEncLeft;
extern long deltaEncRight;

extern long oldEncLeft;
extern long oldEncRight;

extern long accWheelPos;
extern long accEncLeft;
extern long accEncRight;

extern KeyCode_Button btJaune; 
extern KeyCode_Button btBleu;
extern KeyCode_Button btVert;

extern KeyCode_Button btPad1;
extern KeyCode_Button btPad2;
extern KeyCode_Button btPad3;
extern KeyCode_Button btPad4;

extern KeyCode_Button btEncLeft;
extern KeyCode_Button btEncRight;

extern Fsm_Button fsmButton;

extern Report_buttons report_btns;


extern Encoder encWheel;
extern Encoder encLeft;
extern Encoder encRight;
 
#define NB_AXIS 3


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

typedef struct {
  uint16_t multiplier;
  int8_t idx;
  int8_t idx_image;
}stepIdx_t;
extern const stepIdx_t STEP_MULT[11];

enum wheel_mode_t {
  STATE_OFF   = 0x00,  // off state
  X_DIR       = 0x11,  // X direction for hand-wheel
  Y_DIR       = 0x12,  // Y direction for hand-wheel
  Z_DIR       = 0x13,  // Z direction for hand-wheel
  ADJ_SPINDLE = 0x14,  // adjust Spindle speed
  ADJ_FEED    = 0x15,  // adjust Feedrate speed
  A_DIR       = 0x18,  // A direction for hand-wheel ( used X axis )
};

typedef struct {
  wheel_mode_t wheel_mode;
  int8_t idx_image;
}axisCode_t;
extern const axisCode_t AXIS_CODE[7];


extern USBHIDXHC04ESP32 HidVendor;

#define RXD2 1
#define TXD2 2

#define MY_REPORTID_IN 0x04
#define MY_REPORTID_OUT 0x06

void sendToScreen(String msg);

#endif
