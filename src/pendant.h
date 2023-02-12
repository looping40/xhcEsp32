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

#define KBD_STOP         0x16
#define KBD_GOTO_ZERO    0x01
#define KBD_START_PAUSE  0x02
#define KBD_REWIND       0x03
#define KBD_PROBE_Z      0x04
#define KBD_SPINDLE      0x0C
#define KBD_1_DEMI       0x06
#define KBD_SAFE_Z       0x08
#define KBD_HOME         0x09

#define KBD_STEPSIZE_UP  0x18
#define KBD_STEPSIZE_DWN 0x18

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

    /*void setStepEncoder(long delta);
    uint8_t getCurStepIdx();
    bool getCurStepChanged() {return stepChanged;};*/
    void setStepMultiplier(uint8_t stepMul);
    uint8_t getIdxStepMult();

    void update(); //use whb04_out_data content to update interval values

    void setPosAxis(pos_t *newPos);
    bool getAxisPosChanged(uint8_t idxAxis){return posAxisChanged[idxAxis];};
    posAxis_t getAxisPos(uint8_t idxAxis);

    bool getRpmChanged(){return rpmChanged;};
    int getRpm();
    void setRpm(int newRpm);

    bool getFeedChanged(){return feedChanged;};
    int getFeed();
    void setFeed(int newFeed);

    bool getFeedOvrChanged(){return feedOvrChanged;};
    int getFeedOvr();
    void setFeedOvr(uint16_t newFeedOvr);

    bool getSpeedOvrChanged(){return speedOvrChanged;};
    int getSpeedOvr();
    void setSpeedOvr(uint16_t newSpeedOvr);

  private:
    int8_t curAxis = 0;         //value is << 2 , due to encoder steps 
    bool axisChanged = false;
    //int8_t curStepIdx = 0;      //value is << 2 , due to encoder steps
    //bool stepChanged = false; 

    //union{
      posAxis_t curPosAxis[6];
      /*struct{
        struct{
          posAxis_t curPosAxis[3];
        }WC;
        struct{
          posAxis_t curPosAxis[3];
        }MC;
      };*/
    //};
    bool posAxisChanged[6];

    uint16_t curRpm;
    bool rpmChanged = false; 

    uint16_t curFeed;
    bool feedChanged = false;

    uint16_t curFeedOvr;
    bool feedOvrChanged = false;

	  uint16_t curSpeedOvr;
    bool speedOvrChanged = false;

    uint16_t stepMult;
    bool stepMultChanged = false;
};


extern Pendant pendant;

