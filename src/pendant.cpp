#include "pendant.h"
#include "globals.h"
#include "log.h"
#include "mutex"


const int8_t STEP_MULT_IMAGES[11] = {-1, 0, -1, 1, -1, -1, -1, -1, 2, -1, 3};

std::mutex mutext_data;
Pendant pendant;


void Pendant::setAxisFromEncoder(long newVal){
    curAxisChanged |= (curIdxAxis != newVal);
    
    curIdxAxis = newVal;

    if(curIdxAxis < 0){
        curIdxAxis = 0;  
    }else if (curIdxAxis > 6 ) {
        curIdxAxis = 6;
    }
}


uint8_t Pendant::getIdxCurAxis(bool resetChanged) {
    if (resetChanged)
        curAxisChanged = false;
    return curIdxAxis;
}


void Pendant::setAxisFromWheelMode(wheel_mode_t newWheelMode){
    uint8_t newIdxAxis = getAxisIdxFromWheelMode(newWheelMode);
    //appendLog("setAxisFromWheelMode(0x%.2X)=%u\n", newWheelMode, newIdxAxis);
    if (newIdxAxis < 7){
        curAxisChanged |= curIdxAxis != newIdxAxis;
        curIdxAxis = newIdxAxis;
    }else
        appendLog("Error setting axis for %u\n", newWheelMode);
}


wheel_mode_t Pendant::getCurAxisWheelMode(){
    if (curIdxAxis < 7){
        return AXIS_CODE[curIdxAxis].wheel_mode;
    } else {
        return wheel_mode_t::STATE_OFF;
    }
}


uint8_t Pendant::getAxisIdxFromWheelMode(wheel_mode_t aWheelMode){
    switch (aWheelMode){
        case wheel_mode_t::STATE_OFF:
            return 0;
            break;

        case wheel_mode_t::X_DIR:
        case wheel_mode_t::Y_DIR:
        case wheel_mode_t::Z_DIR:
            return aWheelMode - wheel_mode_t::X_DIR + 1;
            break;

        case wheel_mode_t::ADJ_SPINDLE:
            return 4;
            break;

        case wheel_mode_t::ADJ_FEED:
            return 5;
            break;

        case wheel_mode_t::A_DIR:
            return 6;
            break;

        default:
            appendLog("Error getting axis idx to %u\n", aWheelMode);
            return 255;
            break;
    }
}


void Pendant::update(){
    mutext_data.lock();
    setPosAxis(&out_report.pos[0]);
    setRpm(out_report.sspeed);
    setFeed(out_report.feedrate);
    setSpeedOvr(out_report.sspeed_ovr);
    setFeedOvr(out_report.feedrate_ovr);
    setStepMultIdx(out_report.step_mul);
    mutext_data.unlock();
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
    rpmChanged = false;

    mutext_data.lock();
    int tmpRpm = curRpm;
    mutext_data.unlock();
    return tmpRpm;
}


void Pendant::setRpm(int newRpm){
    if (curRpm != newRpm){
        curRpm = newRpm;
        rpmChanged = true;
    }
}


int Pendant::getFeed(){
    _feedChanged = false;

    mutext_data.lock();
    int tmpFeed = curFeed;
    mutext_data.unlock();
    return tmpFeed;
}


void Pendant::setFeed(int newFeed){
    if (curFeed != newFeed){
        curFeed = newFeed;
        _feedChanged = true;
    }
}

int Pendant::getFeedOvr(){
    _feedOvrChanged = false;
    
    mutext_data.lock();
    int tmpFeedOvr = _curFeedOvr;
    mutext_data.unlock();
    return tmpFeedOvr;
}


void Pendant::setFeedOvr(uint16_t newFeedOvr){
    if (_curFeedOvr != newFeedOvr){
        appendLog("setFeedOvr:%u old:%u\n", newFeedOvr, _curFeedOvr);
        _curFeedOvr = newFeedOvr;
        _feedOvrChanged = true;
    }
}


int Pendant::getSpeedOvr(){
    _speedOvrChanged = false;

    mutext_data.lock();
    int tmpOvrChanged = tmpOvrChanged;
    mutext_data.unlock();
    return tmpOvrChanged;
}


void Pendant::setSpeedOvr(uint16_t newSpeedOvr){
    if (_curSpeedOvr != newSpeedOvr){
        appendLog("setSpeedOvr:%u old:%u\n", newSpeedOvr, _curSpeedOvr);
        _curSpeedOvr = newSpeedOvr;
        _speedOvrChanged = true;
    }
}


void Pendant::setStepMultIdx(uint8_t newStepMult){
    newStepMult &= 0x0F;
    
    if (_stepMultIdx){
        _stepMultIdxChanged = _stepMultIdx != newStepMult;
    }
    _stepMultIdx = newStepMult;
}


uint8_t Pendant::getIdxStepMult(){
    return _stepMultIdx;
}

