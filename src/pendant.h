#pragma once

#include <Arduino.h>
#include "globals.h"


enum axis_code {
   Axis_Off   = 0x00,
   Axis_X     = 0x11,
   Axis_Y     = 0x12,
   Axis_Z     = 0x13,
   Axis_A     = 0x18,
   Axis_Feed  = 0x14,
   Axis_Speed = 0x15,
};

/*#define KBD_STOP         0x16
#define KBD_GOTO_ZERO    0x01
#define KBD_START_PAUSE  0x02
#define KBD_REWIND       0x03
#define KBD_PROBE_Z      0x04
#define KBD_SPINDLE      0x0C
#define KBD_1_DEMI       0x06
#define KBD_SAFE_Z       0x08
#define KBD_HOME         0x09

#define KBD_STEPSIZE_UP  0x0D
#define KBD_STEPSIZE_DWN 0x19*/

#define BUTTON_GOTO_ZERO   0x01
#define BUTTON_START_PAUSE 0x02
#define BUTTON_REWIND      0x03
#define BUTTON_PROBE_Z     0x04
#define BUTTON_MACRO_3     0x05
#define BUTTON_HALF        0x06
#define BUTTON_ZERO        0x07
#define BUTTON_SAFE_Z      0x08
#define BUTTON_HOME        0x09
#define BUTTON_MACRO_1     0x0A
#define BUTTON_MACRO_2     0x0B
#define BUTTON_SPINDLE     0x0C
#define BUTTON_STEP_UP     0x0D
#define BUTTON_STEP_DOWN   0x0E
#define BUTTON_MODE        0x0F
#define BUTTON_MACRO_6     0x10
#define BUTTON_MACRO_7     0x12
#define BUTTON_STOP        0x13
#define BUTTON_RESET       0x14





typedef struct {
  int16_t p_int;
  int16_t p_frac;
}posAxis_t;


class Pendant {  
  public:
    void setAxisEncoder( long newVal);
    void setAxis(axis_code newCode);
    axis_code getAxisCode();
    uint8_t getCurAxisIdx();
    bool getAxisChanged() {return axisChanged;};

    void setStepMultiplier(uint8_t newStepMult);
    uint8_t getIdxStepMult();
    //uint16_t getValueStepMult();

    void update(); //use whb04_out_data content to update interval values

    void setPosAxis(pos_t *newPos);
    bool getAxisPosChanged(uint8_t idxAxis){return posAxisChanged[idxAxis];};
    posAxis_t getAxisPos(uint8_t idxAxis);

    bool getRpmChanged(){return rpmChanged;};
    int getRpm();
    void setRpm(int newRpm);

    bool getFeedChanged(){return _feedChanged;};
    int getFeed();
    void setFeed(int newFeed);

    bool getFeedOvrChanged(){return _feedOvrChanged;};
    int getFeedOvr();
    void setFeedOvr(uint16_t newFeedOvr);

    bool getSpeedOvrChanged(){return _speedOvrChanged;};
    int getSpeedOvr();
    void setSpeedOvr(uint16_t newSpeedOvr);

  private:
    int8_t curAxis = 0;         //value is << 2 , due to encoder steps 
    bool axisChanged = false;

    posAxis_t curPosAxis[6];
    bool posAxisChanged[6];

    uint16_t curRpm;
    bool rpmChanged = false; 

    uint16_t curFeed;
    bool _feedChanged = false;

    uint16_t _curFeedOvr = 0;
    bool _feedOvrChanged = false;

	  uint16_t _curSpeedOvr = 0;
    bool _speedOvrChanged = false;

    uint8_t _stepMultIdx = 0;
    bool _stepMultIdxChanged = false;
};


extern Pendant pendant;

