#pragma once

#include <Arduino.h>
#include "globals.h"

extern const int8_t STEP_MULT_IMAGES[11];

#define BUTTON_START_PAUSE 0x01
#define BUTTON_GOTO_ZERO   0x02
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
#define BUTTON_HOME_X      0x15
#define BUTTON_HOME_Y      0x16
#define BUTTON_HOME_Z      0x17
#define BUTTON_HOME_A      0x18
#define BUTTON_ZERO_X      0x19
#define BUTTON_ZERO_Y      0x1A
#define BUTTON_ZERO_Z      0x1B
#define BUTTON_ZERO_A      0x1C

typedef struct {
  int16_t p_int;
  int16_t p_frac;
}posAxis_t;


class Pendant {  
  public:
    //Pendant();
    void setAxisFromEncoder( long newVal);
    void setAxisFromWheelMode(wheel_mode_t newWheelMode);
    wheel_mode_t getCurAxisWheelMode();
    uint8_t getAxisIdxFromWheelMode(wheel_mode_t aWheelMode);
    uint8_t getIdxCurAxis(bool resetChanged=false);
    bool getCurAxisChanged() {return curAxisChanged;};

    void setStepMultIdx(uint8_t newStepMult);
    bool getIdxStepMultChanged() {return _stepMultIdxChanged;};
    uint8_t getIdxStepMult();

    bool recev(arduino_usb_hid_vendor_event_data_t* data);
    void update(); //use whb04_out_data content to update interval values
    void send();
    void print_values();
    void print_hex();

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
    int8_t _curIdxAxis = 0;         //value in [0..6]
    bool curAxisChanged = false;

    posAxis_t _curPosAxis[6];
    bool posAxisChanged[6];

    uint16_t _curRpm;
    bool rpmChanged = false; 

    uint16_t _curFeed;
    bool _feedChanged = false;

    uint16_t _curFeedOvr = 0;
    bool _feedOvrChanged = false;

	  uint16_t _curSpeedOvr = 0;
    bool _speedOvrChanged = false;

    uint8_t _stepMultIdx = 0;
    bool _stepMultIdxChanged = false;
};


extern Pendant pendant;

