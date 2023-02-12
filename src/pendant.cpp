#include "pendant.h"
#include "globals.h"
#include "log.h"

Pendant pendant;

#define NB_AXIS 5
#define MAX_AXIS_INC (NB_AXIS << 2)

uint16_t STEP_MUL[] =    {0, 1, 5, 10, 20, 30, 40, 50, 100, 500 };
uint8_t STEP_IDX_PNG[] = {0, 1, 0,  2,  0,  0,  0,  0 ,  3,   0 }; //1,10,100,1000

void Pendant::setAxisEncoder(long newVal){
    if(newVal){
        curAxis += newVal;
        if(curAxis < 0){
            curAxis = 0;  
        }else if (curAxis > 12){
            curAxis = 12;
        }
        axisChanged = true;
    }
}


uint8_t Pendant::getCurAxisIdx() {
    axisChanged = false; 
    return curAxis >> 2;
}


void Pendant::setAxis(axis_code newCode){
    if ( newCode == axis_code::Axis_Speed){
        curAxis = 5 << 2;
        axisChanged = true;
    } else if ( newCode == axis_code::Axis_Feed){
        curAxis = 6 << 2;
        axisChanged = true;
    } else
        appendLog("Error setting axis\n");
}


axis_code Pendant::getAxisCode(){
    axis_code res;
    switch (curAxis >> 2){
        case 0:
            res = axis_code::Axis_Off;
            break;

        case 1:
            res = axis_code::Axis_X;
            break;
            
        case 2:
            res = axis_code::Axis_Y;
            break;
            
        case 3:
            res = axis_code::Axis_Z;
            break;
            
        case 4:
            res = axis_code::Axis_A;
            break;
            
        case 5:
            res = axis_code::Axis_Speed;
            break;
            
        case 6:
            res = axis_code::Axis_Feed;
            break;
        
        default:
            res = axis_code::Axis_Off;
    }

    return res;
}

uint8_t Pendant::getCurStepIdx() {
    stepMultChanged = false;
     
    stepMult
    return curStepIdx >> 2;
}
/*
void Pendant::setStepEncoder(long delta){
    if(delta){
        curStepIdx += delta;
        if(curStepIdx < 0){
            curStepIdx = 0;
        }else if (curStepIdx > MAX_AXIS_INC){
            curStepIdx = MAX_AXIS_INC;
        }
        stepChanged = true;
    }
}*/

void Pendant::update(){
    setPosAxis(&output_report.pos[0]);
    setRpm(output_report.sspeed);
    setFeed(output_report.feedrate);
    setSpeedOvr(output_report.sspeed_ovr);
    setFeedOvr(output_report.feedrate_ovr);
    setStepMultiplier(output_report.step_mul);
}


void Pendant::setPosAxis(pos_t *newPos){
    static int16_t tmp_int;
    static int16_t tmp_frac;

    for (uint8_t idxAxis=0; idxAxis<6; idxAxis++){
        int8_t isNegative = (newPos[idxAxis].p_frac & 0x8000) != 0;
        if (isNegative){
            tmp_int = -newPos[idxAxis].p_int;
            tmp_frac = newPos[idxAxis].p_frac & 0x7FFF;
        } else {
            tmp_int = newPos[idxAxis].p_int;
            tmp_frac = newPos[idxAxis].p_frac;
        }

        posAxisChanged[idxAxis] = (curPosAxis[idxAxis].p_int != tmp_int ) ||
                                  (curPosAxis[idxAxis].p_frac != tmp_frac);
        
        curPosAxis[idxAxis].p_int = tmp_int;
        curPosAxis[idxAxis].p_frac = tmp_frac;
    }
}


posAxis_t Pendant::getAxisPos(uint8_t idxAxis){
    posAxisChanged[idxAxis] = false;
    return curPosAxis[idxAxis];
}



int Pendant::getRpm(){
    rpmChanged = true;
    return curRpm;
}


void Pendant::setRpm(int newRpm){
    if (curRpm != newRpm){
        curRpm = newRpm;
        rpmChanged = true;
    }
}


int Pendant::getFeed(){
    feedChanged = false;
    return curFeed;
}


void Pendant::setFeed(int newFeed){
    if (curFeed != newFeed){
        curFeed = newFeed;
        feedChanged = true;
    }
}

int Pendant::getFeedOvr(){
    feedOvrChanged = false;
    return curFeedOvr;
}


void Pendant::setFeedOvr(uint16_t newFeedOvr){
    if (curFeedOvr != newFeedOvr){
        curFeedOvr = newFeedOvr;
        feedOvrChanged = true;
    }
}


int Pendant::getSpeedOvr(){
    speedOvrChanged = false;
    return curSpeedOvr;
}


void Pendant::setSpeedOvr(uint16_t newSpeedOvr){
    if (curSpeedOvr != newSpeedOvr){
        curSpeedOvr = newSpeedOvr;
        speedOvrChanged = true;
    }
}


void Pendant::setStepMultiplier(uint8_t newStepMul){
    uint16_t prevStepMult = this->stepMult;
    newStepMul &= 0x0F;
    if ((newStepMul <= 0x09) && (prevStepMult != STEP_MUL[newStepMul])){
        stepMult = STEP_MUL[newStepMul];
        stepMultChanged = true;
    }
}

