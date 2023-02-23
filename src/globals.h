#ifndef globals_h
#define globals_h

#include <Arduino.h>
#include <Button.h>
#include <Encoder.h>
#include "USBHID_HXC04.h"
#include "Report_buttons.h"

#define QUADRA_TO_STEP(a)  (a >> 2)
#define STEP_TO_QUADRA(a)  (a << 2)

extern String COORD_SYS[9];
extern const String AXIS[5];
extern const float STEPS[7];

extern long deltaWheel;
extern long deltaEncLeft;
extern long deltaEncRight;

extern long oldWheelPos;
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

typedef struct {
  uint16_t multiplier;
  uint8_t idx_image;
}stepIdx_t;
extern const stepIdx_t STEP_MULT[11];

enum wheel_mode_t {
  STATE_OFF   = 0x00,  // off state
  X_DIR       = 0x11,  // X direction for hand-wheel
  Y_DIR       = 0x12,  // Y direction for hand-wheel
  Z_DIR       = 0x13,  // Z direction for hand-wheel
  ADJ_SPINDLE = 0x15,  // adjust Spindle speed
  ADJ_FEED    = 0x14,  // adjust Feedrate speed
  A_DIR       = 0x18,  // A direction for hand-wheel ( used X axis )
};

typedef struct {
  wheel_mode_t wheel_mode;
  uint8_t idx_image;
}axisCode_t;
extern const axisCode_t AXIS_CODE[7];


typedef struct{
  uint16_t p_int;
  uint16_t p_frac;
}pos_t;

typedef struct __attribute__((packed))  {
	/* header of our packet */
	uint16_t magic; 
	/* day of the month .. funny i know*/
	uint8_t day;
  pos_t pos[6];

	/* speed */
	uint16_t feedrate_ovr;
	uint16_t sspeed_ovr;
	uint16_t feedrate;
	uint16_t sspeed;

	uint8_t step_mul;
	uint8_t state;
} whb04_out_data;

typedef struct __attribute__((packed)) {
	uint8_t	btn_1;
	uint8_t	btn_2;
	uint8_t	wheel_mode;
	int8_t wheel;
	uint8_t	xor_day;
} whb0x_in_data;


extern whb04_out_data out_report;
extern whb0x_in_data in_report;

extern USBHIDXHC04ESP32 Vendor;

#define RXD2 1
#define TXD2 2

#define MY_REPORTID_IN 0x04
#define MY_REPORTID_OUT 0x06

#endif
