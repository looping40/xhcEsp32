#include "pendant.h"
#include "globals.h"
#include "log.h"


const int8_t STEP_MULT_IMAGES[11] = {-1, 0, -1, 1, -1, -1, -1, -1, 2, -1, 3};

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
    setPosAxis(&out_report.pos[0]);
    setRpm(out_report.sspeed);
    setFeed(out_report.feedrate);
    setSpeedOvr(out_report.sspeed_ovr);
    setFeedOvr(out_report.feedrate_ovr);
    setStepMultIdx(out_report.step_mul);
}

void Pendant::print_values(){
  appendLog("\nwhb04_out_data\n");
  appendLog("magic:0x%Lx\n", out_report.magic);
  appendLog("day:%u\n", out_report.day);
  for(uint8_t i=0;i<6;i++){
    appendLog("pos[%u]:%ld,%ld\n", i, pendant.getAxisPos(i).p_int, pendant.getAxisPos(i).p_frac); 
  }
  appendLog("feedrate_ovr:%lu\n",  out_report.feedrate_ovr);
  appendLog("sspeed_ovr:%lu\n",  out_report.sspeed_ovr);
  appendLog("feedrate:%lu\n",  out_report.feedrate);
  appendLog("sspeed:%lu\n",  out_report.sspeed);
  appendLog("step_mul:%u\n",  out_report.step_mul);
  appendLog("state:%u\n",  out_report.state);

  appendLog("\nwhb04_in_data\n");
  appendLog("btn_1:%u\n", in_report.btn_1);
  appendLog("btn_2:%u\n", in_report.btn_2);
  appendLog("wheel_mode:0x%.2X\n", in_report.wheel_mode);
  appendLog("wheel:%d\n", in_report.wheel);
  appendLog("xor_day:%u\n", in_report.xor_day);
}


void Pendant::print_hex(){
  uint8_t* ptr = (uint8_t*)&out_report;
  appendLog("Recv: ");
  for(int i=0;i<sizeof(out_report);i++){
    appendLog("%.2x ", *ptr);
    ptr++;
  }
  appendLog("\n");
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

    int tmpRpm = curRpm;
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

    int tmpFeed = curFeed;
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
    
    int tmpFeedOvr = _curFeedOvr;
    return tmpFeedOvr;
}


void Pendant::setFeedOvr(uint16_t newFeedOvr){
    if (_curFeedOvr != newFeedOvr){
        //appendLog("setFeedOvr:%u new:%u\n", _curFeedOvr, newFeedOvr);
        _curFeedOvr = newFeedOvr;
        _feedOvrChanged = true;
        print_hex();
    }
}


int Pendant::getSpeedOvr(){
    _speedOvrChanged = false;

    int tmpOvrChanged = tmpOvrChanged;
    return tmpOvrChanged;
}


void Pendant::setSpeedOvr(uint16_t newSpeedOvr){
    if (_curSpeedOvr != newSpeedOvr){
        //appendLog("setSpeedOvr:%u new:%u\n", _curSpeedOvr, newSpeedOvr);
        _curSpeedOvr = newSpeedOvr;
        _speedOvrChanged = true;
        print_hex();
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

