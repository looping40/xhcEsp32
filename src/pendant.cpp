#include "pendant.h"
#include "globals.h"
#include "log.h"

//#define SHOW_HID_PACKET


#define WHBxx_MAGIC 0xFDFE 

Pendant pendant;
bool doCalcSpeed = false;

void IRAM_ATTR onTimerWheel(){
  //pendant.calcSpeed();
  doCalcSpeed = true;
}


void Pendant::calcSpeed(){
    _wheelSpeed = (_curWheelCount - _oldWheelCount) >> 2;
    
    if (_wheelSpeed > 10)
        _wheelSpeed = 10;
    else if (_wheelSpeed < -10)
        _wheelSpeed = -10;
    
    if (_wheelSpeed){
        _oldWheelCount = _curWheelCount;
    }

    //appendLog(">old:%d\n>new:%d\n>speed:%d\n", _oldWheelCount, _curWheelCount, _wheelSpeed);
}


int32_t Pendant::readWheelPos(){
    _curWheelCount = encWheel.read();
    return _curWheelCount;
}


int8_t Pendant::getWheelSpeed() {
    return _wheelSpeed;
};


Pendant::Pendant(){
    _timerWheel = timerBegin(0, 80, true);
    timerAttachInterrupt(_timerWheel, &onTimerWheel, true);
    timerAlarmWrite(_timerWheel, 40000, true);      //40ms period
    timerAlarmEnable(_timerWheel);
}


bool Pendant::recev(arduino_usb_hid_vendor_event_data_t* data){
#define TMP_BUFF_SIZE   42
#define CHUNK_SIZE      7
  static int offset = 0;
  static uint8_t magic_found = 0;
  static uint8_t tmp_buff[TMP_BUFF_SIZE];
  static const uint8_t BLANK[CHUNK_SIZE] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  
  //check if buffer is correctly fill : not full of 0xFF
  if (!memcmp(data->buffer, &BLANK, CHUNK_SIZE)){
    appendLog("Blank found on offset 0x%.2X, droping\n", offset + CHUNK_SIZE);
    magic_found = 0;
    offset = 0;
    return false;
  }
  
  /* check for magic */
  if( *(uint16_t*)data->buffer == WHBxx_MAGIC ){
      offset = 0;
      magic_found = 1;
  }
  
  if( !magic_found )
    return false;

  if( (offset+CHUNK_SIZE) > TMP_BUFF_SIZE )
    return false;

  memcpy( &tmp_buff[offset], data->buffer, CHUNK_SIZE );
  memset((uint8_t *)data->buffer, 0xFF, data->len); //fill recv buff with 0xFF for later check
  offset+=CHUNK_SIZE;
  
  #ifdef SHOW_HID_PACKET
  for(int i=0;i<CHUNK_SIZE;i++)
    appendLog("%.2x ", data[i]);
  appendLog("\n");
  #endif
 
  /* we recive all data ? */
  if( offset < sizeof(whb04_out_data) )
    return false;

  magic_found = 0;
  
  memcpy( &_out_report, &tmp_buff, sizeof(_out_report));

  #ifdef SHOW_HID_PACKET
  appendLog("Receiving: ");
  for(int i=0;i<sizeof(tmp_buff);i++)
    appendLog("%.2x ", tmp_buff[i]);
  appendLog("\n");
  #endif

  update();

  _doSendUsb = true;
  return true;
}


void Pendant::update(){
    setPosAxis(&_out_report.pos[0]);
    setRpm(_out_report.sspeed);
    setFeed(_out_report.feedrate);
    setSpeedOvr(_out_report.sspeed_ovr);
    setFeedOvr(_out_report.feedrate_ovr);
    setStepMultIdx(_out_report.step_mul);
}


void Pendant::send(){
  if (!_doSendUsb)
    return;

  // update XOR key
  _in_report.xor_day = _out_report.day ^ _in_report.btn_1;

  //Set button pressed if needed
  _in_report.btn_1 = report_btns.get(0);
  _in_report.btn_2 = report_btns.get(1);
    
  size_t sent = HidVendor.write((const uint8_t*)(&_in_report), sizeof(_in_report));
  if (sent == sizeof(_in_report)){
    //Serial.printf( "HidVendor write succeeded(%u)\n", sent);
    #ifdef SHOW_HID_PACKET
    appendLog("Sending: ");
    uint8_t *pInt = (uint8_t*)(&_in_report);
    for (uint8_t i=0; i < sizeof(_in_report); i++){
        appendLog( "%.2X ", *pInt);
        pInt++;
    }    
    appendLog("\n");
    #endif
  }else{
    appendLog( "HidVendor write failled req(%u) != sent(%u)\n", sizeof(_in_report), sent);
  }

  _doSendUsb = false;
}


void Pendant::setAxisFromEncoder(long newVal){
    curAxisChanged |= (_curIdxAxis != newVal);
    
    _curIdxAxis = newVal;

    if(_curIdxAxis < 0){
        _curIdxAxis = 0;  
    }else if (_curIdxAxis > 6 ) {
        _curIdxAxis = 6;
    }
}


uint8_t Pendant::getIdxCurAxis(bool resetChanged) {
    if (resetChanged)
        curAxisChanged = false;
    return _curIdxAxis;
}


void Pendant::setAxisFromWheelMode(wheel_mode_en newWheelMode){
    uint8_t newIdxAxis = getAxisIdxFromWheelMode(newWheelMode);
    //appendLog("setAxisFromWheelMode(0x%.2X)=%u\n", newWheelMode, newIdxAxis);
    if (newIdxAxis < 7){
        curAxisChanged |= _curIdxAxis != newIdxAxis;
        _curIdxAxis = newIdxAxis;
    }else
        appendLog("Error setting axis for %u\n", newWheelMode);
}


wheel_mode_en Pendant::getCurAxisWheelMode(){
    if (_curIdxAxis < 7){
        return AXIS_CODE[_curIdxAxis].wheel_mode;
    } else {
        return wheel_mode_en::STATE_OFF;
    }
}


uint8_t Pendant::getAxisIdxFromWheelMode(wheel_mode_en aWheelMode){
    switch (aWheelMode){
        case wheel_mode_en::STATE_OFF:
            return 0;
            break;

        case wheel_mode_en::X_DIR:
        case wheel_mode_en::Y_DIR:
        case wheel_mode_en::Z_DIR:
            return aWheelMode - wheel_mode_en::X_DIR + 1;
            break;

        case wheel_mode_en::ADJ_SPINDLE:
            return 4;
            break;

        case wheel_mode_en::ADJ_FEED:
            return 5;
            break;

        case wheel_mode_en::A_DIR:
            return 6;
            break;

        default:
            appendLog("Error getting axis idx to %u\n", aWheelMode);
            return 255;
            break;
    }
}


void Pendant::print_values(){
  appendLog("\nwhb04_out_data\n");
  appendLog("magic:0x%Lx\n", _out_report.magic);
  appendLog("day:%u\n", _out_report.day);
  for(uint8_t i=0;i<6;i++){
    appendLog("pos[%u]:%ld,%ld\n", i, pendant.getAxisPos(i).p_int, pendant.getAxisPos(i).p_frac); 
  }
  appendLog("feedrate_ovr:%lu\n",  _out_report.feedrate_ovr);
  appendLog("sspeed_ovr:%lu\n",  _out_report.sspeed_ovr);
  appendLog("feedrate:%lu\n",  _out_report.feedrate);
  appendLog("sspeed:%lu\n",  _out_report.sspeed);
  appendLog("step_mul:%u\n",  _out_report.step_mul);
  appendLog("state:%u\n",  _out_report.state);

  appendLog("\nwhb04_in_data\n");
  appendLog("btn_1:%u\n", _in_report.btn_1);
  appendLog("btn_2:%u\n", _in_report.btn_2);
  appendLog("wheel_mode:0x%.2X\n", _in_report.wheel_mode);
  appendLog("wheel:%d\n", _in_report.wheel);
  appendLog("xor_day:%u\n", _in_report.xor_day);
}


void Pendant::print_hex(){
  uint8_t* ptr = (uint8_t*)&_out_report;
  appendLog("Recv: ");
  for(int i=0;i<sizeof(_out_report);i++){
    appendLog("%.2x ", *ptr);
    ptr++;
  }
  appendLog("\n");
}


void Pendant::setPosAxis(posAxis_t *newPos){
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

        posAxisChanged[idxAxis] = (_curPosAxis[idxAxis].p_int != tmp_int ) ||
                                  (_curPosAxis[idxAxis].p_frac != tmp_frac);
        //if (posAxisChanged[idxAxis] ) 
        //    appendLog("posAxisChanged[%u] \n", idxAxis);
        
        _curPosAxis[idxAxis].p_int = tmp_int;
        _curPosAxis[idxAxis].p_frac = tmp_frac;
    }
}


posAxis_t Pendant::getAxisPos(uint8_t idxAxis){
    posAxisChanged[idxAxis] = false;
    return _curPosAxis[idxAxis];
}


int Pendant::getRpm(){
    rpmChanged = false;
    return _curRpm;
}


void Pendant::setRpm(int newRpm){
    if (_curRpm != newRpm){
        //appendLog("Rpm %lu, new=%lu\n", _curRpm, newRpm);
        _curRpm = newRpm;
        rpmChanged = true;
    }
}


int Pendant::getFeed(){
    _feedChanged = false;
    return _curFeed;
}


void Pendant::setFeed(int newFeed){
    if (_curFeed != newFeed){
        _curFeed = newFeed;
        _feedChanged = true;
    }
}


int Pendant::getFeedOvr(){
    _feedOvrChanged = false;
    return _curFeedOvr;
}


void Pendant::setFeedOvr(uint16_t newFeedOvr){
    if ((_curFeedOvr != newFeedOvr) && (newFeedOvr <= 120)){
        //appendLog("setFeedOvr:%u new:%u\n", _curFeedOvr, newFeedOvr);
        _curFeedOvr = newFeedOvr;
        _feedOvrChanged = true;
        //print_hex();
    }
}


int Pendant::getSpeedOvr(){
    _speedOvrChanged = false;
    return _curSpeedOvr;
}


void Pendant::setSpeedOvr(uint16_t newSpeedOvr){
    if ((_curSpeedOvr != newSpeedOvr) && (newSpeedOvr <= 120)){
        //appendLog("setSpeedOvr:%u new:%u\n", _curSpeedOvr, newSpeedOvr);
        _curSpeedOvr = newSpeedOvr;
        _speedOvrChanged = true;
        //print_hex();
    }
}


void Pendant::setStepMultIdx(uint8_t newStepMult){
    newStepMult &= 0x0F;
    
    if (_stepMultIdx){
        _stepMultIdxChanged = _stepMultIdx != newStepMult;
    }
    _stepMultIdx = newStepMult;
}


uint8_t Pendant::getStepMultIdx(){
    return _stepMultIdx;
}


void Pendant::setReport_wheelMode(wheel_mode_en newWheelMode){
    _in_report.wheel_mode = newWheelMode;
}


void Pendant::setReport_wheelSpeed(int8_t newSpeed){
    _in_report.wheel = newSpeed;
}