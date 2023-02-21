#include "pendant.h"
#include "globals.h"
#include "log.h"

Pendant pendant;


void Pendant::setAxisFromEncoder(long newVal){
    curAxisChanged = (curIdxAxis != newVal);
    
    curIdxAxis = newVal;
    if(curIdxAxis < 0){
        curIdxAxis = 0;  
    }else if (curIdxAxis > STEP_TO_QUADRA( 6 )) { //24){
        curIdxAxis = STEP_TO_QUADRA( 6 );  //24
    }
}


uint8_t Pendant::getIdxCurAxis() {
    curAxisChanged = false;
    return curIdxAxis;
}


void Pendant::setAxisFromCode(wheel_mode_t newCode){
    if ( newCode == wheel_mode_t::ADJ_SPINDLE){
        curIdxAxis = STEP_TO_QUADRA( 5 );
        curAxisChanged = true;
    } else if ( newCode == wheel_mode_t::ADJ_FEED){
        curIdxAxis = STEP_TO_QUADRA( 6 );
        curAxisChanged = true;
    } else
        appendLog("Error setting axis\n");
}


wheel_mode_t Pendant::getCurAxisCode(){
    uint8_t idx = QUADRA_TO_STEP(curIdxAxis);
    if (idx <= 6){
        return AXIS_CODE[idx];
    } else {
        return wheel_mode_t::STATE_OFF;
    }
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

