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


struct whb04_out_data{
	/* header of our packet */
	uint16_t	magic; 
	/* day of the month .. funny i know*/
	uint8_t		day;
        struct
        {
          uint16_t	p_int;
          uint16_t	p_frac;
        }pos[6];

	/* speed */
	uint16_t	feedrate_ovr;
	uint16_t	sspeed_ovr;
	uint16_t	feedrate;
	uint16_t	sspeed;

	uint8_t    step_mul;
	uint8_t    state;
};

extern struct whb04_out_data output_report;

extern volatile uint8_t day;

#endif
