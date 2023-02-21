#include "pendant.h"
#include "globals.h"
#include "log.h"

Pendant pendant;


void Pendant::setAxisFromEncoder(long newVal){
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


void Pendant::setAxis(wheel_mode_t newCode){
    if ( newCode == wheel_mode_t::ADJ_SPINDLE){
        curAxis = 5 << 2;
        axisChanged = true;
    } else if ( newCode == wheel_mode_t::ADJ_FEED){
        curAxis = 6 << 2;
        axisChanged = true;
    } else
        appendLog("Error setting axis\n");
}


wheel_mode_t Pendant::getAxisCode(){
    wheel_mode_t res;
    switch (curAxis >> 2){
        case 0:
            res = wheel_mode_t::STATE_OFF;
            break;

        case 1:
            res = wheel_mode_t::X_DIR;
            break;
            
        case 2:
            res = wheel_mode_t::Y_DIR;
            break;
            
        case 3:
            res = wheel_mode_t::Z_DIR;
            break;
            
        case 4:
            res = wheel_mode_t::A_DIR;
            break;
            
        case 5:
            res = wheel_mode_t::ADJ_SPINDLE;
            break;
            
        case 6:
            res = wheel_mode_t::ADJ_FEED;
            break;
        
        default:
            res = wheel_mode_t::STATE_OFF;
    }

    return res;
}


void Pendant::update(){
    setPosAxis(&out_report.pos[0]);
    setRpm(out_report.sspeed);
    setFeed(out_report.feedrate);
    setSpeedOvr(out_report.sspeed_ovr);
    setFeedOvr(out_report.feedrate_ovr);
    setStepMultiplier(out_report.step_mul);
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
    _feedChanged = false;
    return curFeed;
}


void Pendant::setFeed(int newFeed){
    if (curFeed != newFeed){
        curFeed = newFeed;
        _feedChanged = true;
    }
}

int Pendant::getFeedOvr(){
    _feedOvrChanged = false;
    return _curFeedOvr;
}


void Pendant::setFeedOvr(uint16_t newFeedOvr){
    if (_curFeedOvr != newFeedOvr){
        _curFeedOvr = newFeedOvr;
        _feedOvrChanged = true;
    }
}


int Pendant::getSpeedOvr(){
    _speedOvrChanged = false;
    return _curSpeedOvr;
}


void Pendant::setSpeedOvr(uint16_t newSpeedOvr){
    if (_curSpeedOvr != newSpeedOvr){
        _curSpeedOvr = newSpeedOvr;
        _speedOvrChanged = true;
    }
}


void Pendant::setStepMultiplier(uint8_t newStepMult){
    newStepMult &= 0x0F;
    
    if (_stepMultIdx){
        _stepMultIdxChanged = _stepMultIdx != newStepMult;
    }
    _stepMultIdx = newStepMult;
}


uint8_t Pendant::getIdxStepMult(){
    return _stepMultIdx;
}

