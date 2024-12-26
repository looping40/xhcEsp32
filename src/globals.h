#ifndef globals_h
#define globals_h

#include <Arduino.h>
#include <Button.h>
#include <Encoder.h>
#include <Wire.h>
#include "USBHID_HXC04.h"
#include "Report_buttons.h"
#include "cde_fsm.h"


extern long deltaEncLeft;
extern long deltaEncRight;

extern long oldEncLeft;
extern long oldEncRight;

/*extern long accWheelPos;
extern long accEncLeft;
extern long accEncRight;*/

extern KeyCode_Button btJaune; 
extern KeyCode_Button btBleu;
extern KeyCode_Button btVert;

extern KeyCode_Button btPad1;
extern KeyCode_Button btPad2;
extern KeyCode_Button btPad3;
extern KeyCode_Button btPad4;

extern KeyCode_Button btEstop;

extern KeyCode_Button btEncLeft;
extern KeyCode_Button btEncRight;

extern Fsm_Button fsmButton;

extern Report_buttons report_btns;


extern Encoder encWheel;
extern Encoder encLeft;
extern Encoder encRight;

extern bool doCalcSpeed;
 
#define NB_AXIS 3


enum button_en{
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


enum buttonCode_en {
  BUTTON_START_PAUSE = 0x01,
  BUTTON_GOTO_ZERO   = 0x02,
  BUTTON_REWIND      = 0x03,
  BUTTON_PROBE_Z     = 0x04,
  BUTTON_MACRO_3     = 0x05,
  BUTTON_HALF        = 0x06,
  BUTTON_ZERO        = 0x07,
  BUTTON_SAFE_Z      = 0x08,
  BUTTON_HOME        = 0x09,
  BUTTON_MACRO_1     = 0x0A,
  BUTTON_MACRO_2     = 0x0B,
  BUTTON_SPINDLE     = 0x0C,
  BUTTON_STEP_UP     = 0x0D,
  BUTTON_STEP_DOWN   = 0x0E,
  BUTTON_MODE        = 0x0F,
  BUTTON_MACRO_6     = 0x10,
  BUTTON_MACRO_7     = 0x12,
  BUTTON_STOP        = 0x13,
  BUTTON_RESET       = 0x14,
  BUTTON_HOME_X      = 0x15,
  BUTTON_HOME_Y      = 0x16,
  BUTTON_HOME_Z      = 0x17,
  BUTTON_HOME_A      = 0x18,
  BUTTON_ESTOP       = 0x19,

  BUTTON_NOT_USED
};

typedef struct {
  uint16_t multiplier;
  int8_t idx;
  int8_t idx_image;
}stepIdx_t;
extern const stepIdx_t STEP_MULT[11];

enum wheel_mode_en {
  STATE_OFF   = 0x00,  // off state
  X_DIR       = 0x11,  // X direction for hand-wheel
  Y_DIR       = 0x12,  // Y direction for hand-wheel
  Z_DIR       = 0x13,  // Z direction for hand-wheel
  ADJ_SPINDLE = 0x14,  // adjust Spindle speed
  ADJ_FEED    = 0x15,  // adjust Feedrate speed
  A_DIR       = 0x18,  // A direction for hand-wheel ( used X axis )
};

typedef struct {
  wheel_mode_en wheel_mode;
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
