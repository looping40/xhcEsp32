#include <Arduino.h>

#include "log.h"
#include "screens.h"
#include "globals.h"
#include "pendant.h"
#include "Report_buttons.h"
#include "toolbar.h"
#include "cde_fsm.h"

#define printDbg
#define DBG_FSM

State_init state_init;
State_main state_main;
State_override_feed state_override_feed;
State_override_spindle state_override_spindle;
State_home_axis state_home_axis;
State_setZero_axis state_touchOff_axis;
State_gotoZero_axis state_gotoZero_axis;
Fsm_xhc04 fsmScreen(&state_init);

bool _commState = false;
bool _commStateChanged = false;
void setCommState(bool newCommState){
  if (_commState != newCommState){
  _commStateChanged = true;
  _commState = newCommState;
  appendLog("commState is now %u\n", _commState);
  }
}
bool getCommState(){
  _commStateChanged = false;
  return _commState;
}


void fsm_task(){
  if (btEstop.pressed()){
    appendLog("requesting EStop\n");
    report_btns.press(&btEstop, BUTTON_HOME);
  }

  cdeFsm_en cde = fsm_cde.get();
  if (cde != CDE_NONE){
    #ifdef DBG_FSM
    appendLog("FSM sending cde=%u\n", cde);
    #endif    
    fsmToolbar.trigger(cde);
    fsmScreen.trigger(cde);
  }
  
  fsmButton.run_machine();
  fsmToolbar.run_machine();
  fsmScreen.run_machine();
  report_btns.release_keys();
}


//*********************************** Fsm_xhc04  **************************//
Fsm_xhc04::Fsm_xhc04(State* initial_state) : Fsm(initial_state){
  #ifdef DBG_FSM
  appendLog("Fsm_xhc04::Fsm_xhc04 with initial_state %p\n", initial_state);
  #endif  
}


void Fsm_xhc04::run_machine(){
  Fsm::run_machine();
  update_screen();
}


void Fsm_xhc04::update_screen(){
  State* curr_state = getCurrentState();
  if (curr_state != nullptr)
    ((State_xhc04*)curr_state)->update_screen();
  else
    appendLog("update_screen failed: no state\n");
}


//*********************************** State_xhc04 **************************//
uint8_t State_xhc04::getNextIdxStepMult(uint8_t curIdx, int8_t delta){
  if (delta > 0)
    while (( curIdx < (sizeof(STEP_MULT)/sizeof(STEP_MULT[0]))-1) && delta){
      curIdx++;
      if (STEP_MULT[curIdx].idx)
        delta--;
      if (!delta)
        break;
    }

  if (delta < 0)
    while ( (curIdx>1) && delta){
      curIdx--;
      if (STEP_MULT[curIdx].idx)
        delta++;
      if (!delta)
        break;
    }

  return curIdx;
}


uint8_t State_xhc04::getNextIdxAxis(uint8_t curIdx, int8_t delta){
  if (!delta)
    return curIdx;
    
  if (delta > 0){
    while (( curIdx < (sizeof(AXIS_CODE)/sizeof(AXIS_CODE[0]))-1) && (delta>0)){
      curIdx++;
      if ((AXIS_CODE[ curIdx].wheel_mode != wheel_mode_en::ADJ_SPINDLE) && (AXIS_CODE[curIdx].wheel_mode != wheel_mode_en::ADJ_FEED))
        delta--;
    }
    //appendLog("+curIdx=%u\n", curIdx);
  }

  if (delta < 0){
    while ( (curIdx>=1) && (delta < 0)){
      curIdx--;
      if ((AXIS_CODE[curIdx].wheel_mode != wheel_mode_en::ADJ_SPINDLE) && (AXIS_CODE[curIdx].wheel_mode != wheel_mode_en::ADJ_FEED))
        delta++;
    }
    //appendLog("-curIdx=%u\n", curIdx);
  }

  return curIdx;
}



//*********************************** Init **************************//
void State_init::on_enter(){
  Serial1.begin(9600, SERIAL_8N1, RXD2, TXD2); 
  
  #ifdef DBG_FSM
  appendLog("state_init...\n");
  #endif 

  fsmScreen.add_transition(&state_init, &state_main,
                     CDE_MAIN,
                     NULL);

  fsmScreen.add_transition(&state_main, &state_override_feed,
                     CDE_OVERRIDE_FEED,
                     NULL);

  fsmScreen.add_transition(&state_override_feed, &state_main, 
                     CDE_MAIN,
                     NULL);          

  fsmScreen.add_transition(&state_main, &state_override_spindle,
                     CDE_OVERRIDE_SPINDLE,
                     NULL);

  fsmScreen.add_transition(&state_override_spindle, &state_main, 
                     CDE_MAIN,
                     NULL);  

  fsmScreen.add_transition(&state_main, &state_home_axis,
                     CDE_HOME_AXIS,
                     NULL);

  fsmScreen.add_transition(&state_home_axis, &state_main,
                     CDE_MAIN,
                     NULL); 

  fsmScreen.add_transition(&state_main, &state_touchOff_axis,
                     CDE_SET_ZERO_AXIS,
                     NULL);

  fsmScreen.add_transition(&state_touchOff_axis, &state_main,
                     CDE_MAIN,
                     NULL);

  fsmScreen.add_transition(&state_main, &state_gotoZero_axis,
                     CDE_GOTO_ZERO_AXIS,
                     NULL);

  fsmScreen.add_transition(&state_gotoZero_axis, &state_main,
                     CDE_MAIN,
                     NULL);


  btBleu.begin();
  btJaune.begin();
  btVert.begin();

  btEncLeft.begin();
  btEncRight.begin();

  btPad1.begin();
  btPad2.begin();
  btPad3.begin();
  btPad4.begin();

  btEstop.begin();

  sendToScreen("bauds=115200");
  Serial1.flush();
  Serial1.end();
  Serial1.begin(115200, SERIAL_8N1, RXD2, TXD2); 
  delay(2000);

  //fsmScreen.run_machine(); 

  fsm_cde.set( CDE_MAIN );
  fsm_cde.set( CDE_TB_0 );
  
  #ifdef DBG_FSM
  appendLog ("fsmScreen init done.\n");
  #endif 
}


//*********************************** Main **************************//
void State_main::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_main::on_enter\n");
  #endif

  sendToScreen ("page 0");

  //X pos workspace position
  sendToScreen ("w0i.val=" + String(pendant.getAxisPos(0).p_int));
  sendToScreen ("w0f.val=" + String(pendant.getAxisPos(0).p_frac));

  //X pos machine position
  sendToScreen ("m0i.val=" + String(pendant.getAxisPos(3).p_int));
  sendToScreen ("m0f.val=" + String(pendant.getAxisPos(3).p_frac));

  //Y pos workspace position
  sendToScreen ("w1i.val=" + String(pendant.getAxisPos(1).p_int));
  sendToScreen ("w1f.val=" + String(pendant.getAxisPos(1).p_frac));
  
  //Y pos machine position
  sendToScreen ("m1i.val=" + String(pendant.getAxisPos(4).p_int));
  sendToScreen ("m1f.val=" + String(pendant.getAxisPos(4).p_frac));

  //Z pos workspace position
  sendToScreen ("w2i.val=" + String(pendant.getAxisPos(2).p_int));
  sendToScreen ("w2f.val=" + String(pendant.getAxisPos(2).p_frac));

  //Z pos machine position
  sendToScreen ("m2i.val=" + String(pendant.getAxisPos(5).p_int));
  sendToScreen ("m2f.val=" + String(pendant.getAxisPos(5).p_frac));

  sendToScreen ("p1.pic=" + String(STEP_MULT[pendant.getStepMultIdx()].idx_image));

  if (curToolbar == 0){
    appendLog("Toolbar is 0\n");
    fsm_cde.set(CDE_TB_0);
  }else{
    appendLog("Toolbar is 1\n");
    fsm_cde.set(CDE_TB_1);
  }

  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");

  appendLog("On Main\n");
}


void State_main::on_state(){
  //Manage axis selection
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));  
  pendant.setReport_wheelMode(pendant.getCurAxisWheelMode());

  //Manage step multiplier
  if (!getIdxTargetStepMult())
    setIdxTargetStepMult( pendant.getStepMultIdx());   //init
  else
    setIdxTargetStepMult( getNextIdxStepMult(getIdxTargetStepMult(), deltaEncRight));

  //Manage step multiplier
  if(getIdxTargetStepMult() > pendant.getStepMultIdx()){
    //appendLog("+idxTargetStepMult=%d  linuxcnc=%d\n", getIdxTargetStepMult(), pendant.getStepMultIdx());
    if(report_btns.press(&fsmButton, BUTTON_STEP_UP)){
      //appendLog("Pressed BUTTON_STEP_UP\n");
    }
  }
  if (getIdxTargetStepMult() < pendant.getStepMultIdx() ){
    //appendLog("-idxTargetStepMult=%d  linuxcnc=%d\n", getIdxTargetStepMult(), pendant.getStepMultIdx());
    if(report_btns.press(&fsmButton, BUTTON_STEP_DOWN)){
      //appendLog("Pressed BUTTON_STEP_DOWN\n");
    }
  } 

  pendant.readWheelPos();

  //Manage wheel
  if (doCalcSpeed){
    pendant.calcSpeed();
    doCalcSpeed = false;
  }
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());

  //if (pendant.getWheelSpeed())
  //  appendLog(">wheelSpeed:%d\n", pendant.getWheelSpeed());

  //Manage toolbar
  if (btVert.pressed()){
    if (curToolbar == 0){
      appendLog("Toolbar set to 1\n");
      fsm_cde.set(CDE_TB_1);
      curToolbar = 1;
    }else{
      appendLog("Toolbar set to 0\n");
      fsm_cde.set(CDE_TB_0);
      curToolbar = 0;
    }
  }
}


void State_main::on_exit(){
  fsm_cde.set(CDE_TB_IDLE);
}


void State_main::update_screen(){
  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  if (pendant.getCurAxisChanged() && (pendant.getIdxCurAxis(true) < 7)){
    sendToScreen ("p0.pic=" + String(AXIS_CODE[ pendant.getIdxCurAxis()].idx_image ));
    //appendLog("_curIdxAxis is now %u\n", pendant.getIdxCurAxis());
  }

  if (pendant.getIdxStepMultChanged() && (pendant.getStepMultIdx() > -1) && (pendant.getStepMultIdx() < 11)){  //when 0 -> step not supported
    sendToScreen ("p1.pic=" + String(STEP_MULT[pendant.getStepMultIdx()].idx_image ));
  }

  //X (or A) pos workspace position
  if (pendant.getAxisPosChanged(0)){
    switch (pendant.getCurAxisWheelMode()){
      case wheel_mode_en::X_DIR:
        sendToScreen ("w0i.val=" + String(pendant.getAxisPos(0).p_int));
        sendToScreen ("w0f.val=" + String(pendant.getAxisPos(0).p_frac));
        break;

      case wheel_mode_en::A_DIR:
        sendToScreen ("w3i.val=" + String(pendant.getAxisPos(0).p_int));
        sendToScreen ("w3f.val=" + String(pendant.getAxisPos(0).p_frac));
        break;
    }
  }
  //X (or A) pos machine position
  if (pendant.getAxisPosChanged(3)){
    switch (pendant.getCurAxisWheelMode()){
      case wheel_mode_en::X_DIR:
        sendToScreen ("m0i.val=" + String(pendant.getAxisPos(3).p_int));
        sendToScreen ("m0f.val=" + String(pendant.getAxisPos(3).p_frac));
        break;

      case wheel_mode_en::A_DIR:
        sendToScreen ("m3i.val=" + String(pendant.getAxisPos(3).p_int));
        sendToScreen ("m3f.val=" + String(pendant.getAxisPos(3).p_frac));
        break;
    }
  }

    //Y pos workspace position
  if (pendant.getAxisPosChanged(1)){
    sendToScreen ("w1i.val=" + String(pendant.getAxisPos(1).p_int));
    sendToScreen ("w1f.val=" + String(pendant.getAxisPos(1).p_frac));
  }
  //Y pos machine position
  if (pendant.getAxisPosChanged(4)){
    sendToScreen ("m1i.val=" + String(pendant.getAxisPos(4).p_int));
    sendToScreen ("m1f.val=" + String(pendant.getAxisPos(4).p_frac));
  }

  //Z pos workspace position
  if (pendant.getAxisPosChanged(2)){
    sendToScreen ("w2i.val=" + String(pendant.getAxisPos(2).p_int));
    sendToScreen ("w2f.val=" + String(pendant.getAxisPos(2).p_frac));
  }
  //Z pos machine position
  if (pendant.getAxisPosChanged(5)){
    sendToScreen ("m2i.val=" + String(pendant.getAxisPos(5).p_int));
    sendToScreen ("m2f.val=" + String(pendant.getAxisPos(5).p_frac));
  }

  //Rpm
  if (pendant.getRpmChanged()){
    sendToScreen("rpm.val=" + String(pendant.getRpm()));
  }

  //Feed
  if (pendant.getFeedChanged()){
    sendToScreen("feed.val=" + String(pendant.getFeed()));
  }
}


//*********************************** Override feed **************************//
void State_override_feed::on_enter(){
  #ifdef DBG_FSM
  appendLog("page OVERRIDE_FEED\n");
  #endif
  
  sendToScreen ("page 1");
  sendToScreen ("j0.val=" + String((int)(0.8333*pendant.getFeedOvr())));
  //appendLog("j0.val=%s\n", String((int)(0.8333*pendant.getFeedOvr())).c_str());
  sendToScreen ("n0.val=" + String(pendant.getFeedOvr()));
  sendToScreen ("feed.val=" + String(pendant.getFeed()));

  savedCurAxisWheelMode = pendant.getCurAxisWheelMode();
  savedCurIdxStepMult = pendant.getStepMultIdx();
  //appendLog("saving WheelMode=0x%.2X  IdxStepMul=%u\n", savedCurAxisWheelMode, savedCurIdxStepMult);
  pendant.setAxisFromWheelMode(wheel_mode_en::ADJ_FEED);
  pendant.setReport_wheelMode(wheel_mode_en::ADJ_FEED);
  
  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");  
}


void State_override_feed::on_state(){
  pendant.readWheelPos();

  //Manage wheel
  if (doCalcSpeed){
    pendant.calcSpeed();
    doCalcSpeed = false;
  }
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());
  
  #ifdef printDbg
  //FIXME appendLog("feedOvr: %d\n", deltaWheel);
  #endif

  if (btJaune.pressed() or btBleu.pressed()){
    //res = bt_Cancel;
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_override_feed::on_exit(){
  //appendLog("restoring WheelMode=0x%.2X  IdxStepMul=%u\n", savedCurAxisWheelMode, savedCurIdxStepMult);
  pendant.setAxisFromWheelMode(savedCurAxisWheelMode);
  pendant.setStepMultIdx(savedCurIdxStepMult);
  pendant.setReport_wheelMode(savedCurAxisWheelMode);//in_report.wheel_mode = savedCurAxisWheelMode;
}


void State_override_feed::update_screen(){
  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  if (pendant.getFeedOvrChanged()){
    sendToScreen ("j0.val=" + String((int)(0.8333*pendant.getFeedOvr())));
    //appendLog("j0.val=%s\n", String((int)(0.8333*pendant.getFeedOvr())).c_str());
    sendToScreen ("n0.val=" + String(pendant.getFeedOvr()));
  }

  if(pendant.getFeedChanged()){    
    sendToScreen ("feed.val=" + String(pendant.getFeed()));
  }
}



//*********************************** Override spindle **************************//
void State_override_spindle::on_enter(){
  #ifdef DBG_FSM
  appendLog("page OVERRIDE SPINDLE\n");
  #endif
  sendToScreen ("page 2");
  sendToScreen ("j0.val=" + String((int)(0.8333*pendant.getSpeedOvr())));
  sendToScreen ("n0.val=" + String(pendant.getSpeedOvr()));
  sendToScreen ("rpm.val=" + String(pendant.getRpm()));
  
  //appendLog("saving=%u\n", pendant.getSpeedOvr());
  savedCurAxisWheelMode = pendant.getCurAxisWheelMode();
  savedCurIdxStepMult = pendant.getStepMultIdx();

  pendant.setAxisFromWheelMode(wheel_mode_en::ADJ_SPINDLE);
  pendant.setReport_wheelMode(wheel_mode_en::ADJ_SPINDLE);
  
  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");
}


void State_override_spindle::on_state(){
  pendant.readWheelPos();

  //Manage wheel
  if (doCalcSpeed){
    pendant.calcSpeed();
    doCalcSpeed = false;
  }
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());

  if (btJaune.pressed() || btJaune.pressed()){
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_override_spindle::on_exit(){
  pendant.setAxisFromWheelMode(savedCurAxisWheelMode);
  pendant.setStepMultIdx(savedCurIdxStepMult);
  pendant.setReport_wheelMode(savedCurAxisWheelMode);//in_report.wheel_mode = savedCurAxisWheelMode;
}


void State_override_spindle::update_screen(){
  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  if (pendant.getSpeedOvrChanged()){
    sendToScreen ("j0.val=" + String((int)(0.8333*pendant.getSpeedOvr())));
    sendToScreen ("n0.val=" + String(pendant.getSpeedOvr()));  
  }

  if(pendant.getRpmChanged()){    
    sendToScreen ("rpm.val=" + String(pendant.getRpm()));
  }
}


//*********************************** Home_axis **************************//
void State_home_axis::on_enter(){
  #ifdef DBG_FSM
  appendLog("page HOME AXIS\n");
  #endif
  sendToScreen ("page 4");
  
  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");
}


void State_home_axis::on_state(){
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));
  pendant.setReport_wheelMode(pendant.getCurAxisWheelMode());

  if(btEncLeft.pressed()){
    #ifdef printDbg
    //FIXME appendLog("Call home axis on %u\n" + QUADRA_TO_STEP(idxAxis));
    #endif
    
    //request homing
    switch(pendant.getIdxCurAxis()){
      case 0:
        appendLog("Requesting HOME AXIS All\n");
        report_btns.press(&btEncLeft, BUTTON_HOME);
        break;

      case 1:
        appendLog("Requesting HOME AXIS X\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_X);
        break;

      case 2:
        appendLog("Requesting HOME AXIS Y\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_Y);
        break;

      case 3:
        appendLog("Requesting HOME AXIS Z\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_Z);
        break;

      case 4:
        appendLog("Requesting HOME AXIS A\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_A);
        break;
    }    
  }

  if (btPad1.pressed() || btPad2.pressed() || btBleu.pressed() || btJaune.pressed()){
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_home_axis::update_screen(){
  #ifdef DBG_FSM
  //appendLog("- home_axis::update_screen\n");
  #endif

  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  uint8_t i = 0;
  while (i < 7) {
    switch (i){
      case 0:
      case 1:
      case 2:
      case 3:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i) + ".val=1");
        } else {
          sendToScreen ("r" + String(i) + ".val=0");
        }
        break;

      case 4:
      case 5:
        break;

      case 6:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i-2) + ".val=1");
        } else {
          sendToScreen ("r" + String(i-2) + ".val=0");
        }
        break;
    }
    
    i++;
  }
}


//*********************************** SetZero_axis **************************//
void State_setZero_axis::on_enter(){
  //isBtReady[en_Pad2] = true;
  #ifdef DBG_FSM
  appendLog("page SET ZERO AXIS\n");
  #endif
  sendToScreen ("page 3");
  
  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");
}


void State_setZero_axis::on_state(){
  //Manage axis selection
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));  
  pendant.setReport_wheelMode(pendant.getCurAxisWheelMode());

  if(btEncLeft.pressed()){
    #ifdef printDbg
    appendLog("Call touchoff on axis %u\n" + pendant.getIdxCurAxis());
    #endif
    
    //Request zero for current axis
    switch (pendant.getIdxCurAxis()) {
      case 0:
        appendLog("Zero all axis\n");
        report_btns.press(&btEncLeft, BUTTON_ZERO);
        break;

      case 1:
        appendLog("Zero X axis\n");
        report_btns.press(&btEncLeft, BUTTON_ZERO);
        break;

      case 2:
        appendLog("Zero Y axis\n");
        report_btns.press(&btEncLeft, BUTTON_ZERO);
        break;

      case 3:
        appendLog("Zero Z axis\n");
        report_btns.press(&btEncLeft, BUTTON_ZERO);
        break;
      
      default:
        appendLog("Zero A axis\n");
        report_btns.press(&btEncLeft, BUTTON_ZERO);
        break;
      }    
  }

  if (btPad1.pressed() || btPad2.pressed() || btBleu.pressed() || btJaune.pressed()){
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_setZero_axis::update_screen(){
  #ifdef DBG_FSM
  //appendLog("- touchOff_axis::update_screen\n");
  #endif

  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  uint8_t i = 0;
  while (i < 7) {
    switch (i){
      case 0:
      case 1:
      case 2:
      case 3:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i) + ".val=1");
        } else {
          sendToScreen ("r" + String(i) + ".val=0");
        }
        break;

      case 4:
      case 5:
        break;

      case 6:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i-2) + ".val=1");
        } else {
          sendToScreen ("r" + String(i-2) + ".val=0");
        }
        break;
    }
    
    i++;
  }
};


//*********************************** GotoZero_axis **************************//
void State_gotoZero_axis::on_enter(){
  //isBtReady[en_Pad2] = true;
  #ifdef DBG_FSM
  appendLog("page GOTO ZERO AXIS\n");
  #endif
  sendToScreen ("page 5");

  //update comm state
  if (_commState){
    sendToScreen ("comm.bco=1024");
  }else{
    sendToScreen ("comm.bco=63488");
  }
  sendToScreen ("vis comm,1");
}


void State_gotoZero_axis::on_state(){
  //Manage axis selection
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));  
  pendant.setReport_wheelMode(pendant.getCurAxisWheelMode());

  if(btEncLeft.pressed()){
    #ifdef printDbg
    appendLog("Call gotoZero on axis %u\n" + pendant.getIdxCurAxis());
    #endif
    
    //Request touchoff for current axis
    switch (pendant.getIdxCurAxis()) {
    case 0:
      appendLog("Goto zero all axis\n");
      report_btns.press(&btEncLeft, BUTTON_GOTO_ZERO);
      break;

    case 1:
      appendLog("Goto zero X axis\n");
      report_btns.press(&btEncLeft, BUTTON_GOTO_ZERO);
      break;

    case 2:
      appendLog("Goto zero Y axis\n");
      report_btns.press(&btEncLeft, BUTTON_GOTO_ZERO);
      break;

    case 3:
      appendLog("Goto zero Z axis\n");
      report_btns.press(&btEncLeft, BUTTON_GOTO_ZERO);
      break;
    
    default:
      appendLog("Goto zero A axis\n");
      report_btns.press(&btEncLeft, BUTTON_GOTO_ZERO);
      break;
    }    
  }

  if (btPad1.pressed() || btPad2.pressed() || btBleu.pressed() || btJaune.pressed()){
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_gotoZero_axis::update_screen(){
  #ifdef DBG_FSM
  //appendLog("- State_gotoZero_axis::update_screen\n");
  #endif

  if (_commStateChanged ){
    if (getCommState()){
      sendToScreen ("comm.bco=1024");
    }else{
      sendToScreen ("comm.bco=63488");
    }
  }

  uint8_t i = 0;
  while (i < 7) {
    switch (i){
      case 0:
      case 1:
      case 2:
      case 3:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i) + ".val=1");
        } else {
          sendToScreen ("r" + String(i) + ".val=0");
        }
        break;

      case 4:
      case 5:
        break;

      case 6:
        if (pendant.getIdxCurAxis() == i){
          sendToScreen ("r" + String(i-2) + ".val=1");
        } else {
          sendToScreen ("r" + String(i-2) + ".val=0");
        }
        break;
    }
    
    i++;
  }
};


