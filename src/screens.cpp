#include <Arduino.h>

#include "log.h"
#include "screens.h"
#include "globals.h"
#include "pendant.h"
#include "Report_buttons.h"

//#define printDbg
//#define DBG_FSM

void sendToScreen(String msg){
  Serial1.print(msg + char(0xFF) + char(0xFF) + char(0xFF));
   //Serial1.write( 0xFF); Serial1.write( 0xFF); Serial1.write( 0xFF);
}


State_init state_init;
State_main state_main;
State_override_feed state_override_feed;
State_override_spindle state_override_spindle;
State_home_axis state_home_axis;
State_touchOff_axis state_touchOff_axis;

Fsm_xhc04 fsmScreen(&state_init);

Fsm_xhc04::Fsm_xhc04(State* initial_state) : Fsm(initial_state){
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

Cde_fsm fsm_cde;

void fsm_task(){
  cde_fsm cde = fsm_cde.get();
  if (cde != NO_CDE){
    #ifdef DBG_FSM
    appendLog("FSM sending cde=%u\n", cde);
    #endif
    fsmScreen.trigger(cde);
  }
  
  fsmButton.run_machine();
  fsmScreen.run_machine();
  report_btns.release_keys();
}

//*********************************** Init **************************//
void State_init::on_enter(){
  Serial.begin(230400); 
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
                     CDE_ZERO_AXIS,
                     NULL);

  fsmScreen.add_transition(&state_touchOff_axis, &state_main,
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

  sendToScreen("bauds=115200");
  Serial1.flush();
  Serial1.end();
  Serial1.begin(115200, SERIAL_8N1, RXD2, TXD2); 
  delay(2000);

  fsmScreen.run_machine(); 

  fsm_cde.set( CDE_MAIN );

  #ifdef DBG_FSM
  appendLog ("fsm int done.\n");
  #endif 
}


//*********************************** Main **************************//
void State_main::on_enter(){
  #ifdef DBG_FSM
  appendLog("page main\n");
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

  sendToScreen ("p1.pic=" + String(STEP_MULT_IMAGES[pendant.getStepMultIdx()] + 14));

  appendLog("On Main\n");
}

void State_main::on_state(){
  //Manage axis selection
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));  
  pendant.setReport_wheelMode(pendant.getCurAxisWheelMode());//in_report.wheel_mode = pendant.getCurAxisWheelMode();

  //Manage step multiplier
  if (!idxTargetStepMult)
    idxTargetStepMult = pendant.getStepMultIdx();   //init
  else
    idxTargetStepMult = getNextIdxStepMult(idxTargetStepMult, deltaEncRight);

  if(idxTargetStepMult >  pendant.getStepMultIdx()){
    //appendLog("+idxTargetStepMult=%d  linuxcnc=%d\n", idxTargetStepMult, pendant.getStepMultIdx());
    if(report_btns.press(&fsmButton, BUTTON_STEP_UP)){
      appendLog("Pressed BUTTON_STEP_UP\n");
    }
  }
  if (idxTargetStepMult < pendant.getStepMultIdx() ){
    //appendLog("-idxTargetStepMult=%d  linuxcnc=%d\n", idxTargetStepMult, pendant.getStepMultIdx());
    if(report_btns.press(&fsmButton, BUTTON_STEP_DOWN)){
      appendLog("Pressed BUTTON_STEP_DOWN\n");
    }
  } 

  //Manage wheel
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());// in_report.wheel = deltaWheel;

  if (btBleu.pressed()){
    appendLog("requesting OVERRIDE_FEED\n");
    fsm_cde.set(CDE_OVERRIDE_FEED);
  } else if (btJaune.pressed()){
    appendLog("requesting OVERRIDE_SPINDLE\n");
    fsm_cde.set(CDE_OVERRIDE_SPINDLE);
  } 
  
  if (btPad1.pressed()){
    appendLog("requesting HOME_AXIS\n");
    fsm_cde.set(CDE_HOME_AXIS);
  } 
  
  if (btPad2.pressed()){
    /*if (pendant.getIdxCurAxis()){
      appendLog("requesting ZERO_AXIS\n");
      fsm_cde.set(CDE_ZERO_AXIS);
    }else{
      //Show message : "select axis to zero"
      sendToScreen("vis t12,1");
      sendToScreen("ti0.en=1");
      appendLog("Select axis for ZERO\n");
    }*/
    //Request touchoff for current axis
    switch (pendant.getCurAxisWheelMode()) {
    case wheel_mode_t::STATE_OFF :
      appendLog("Zero all axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;

    case wheel_mode_t::X_DIR :
      appendLog("Zero X axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;

    case wheel_mode_t::Y_DIR :
      appendLog("Zero Y axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;

    case wheel_mode_t::Z_DIR :
      appendLog("Zero Z axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;
    
    case wheel_mode_t::A_DIR :
      appendLog("Zero A axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;
    }
  }
  
  if (btPad3.pressed()){
    appendLog("Pressing button BUTTON_START_PAUSE\n");
    report_btns.press(&btPad3, BUTTON_START_PAUSE);
  }
  
  if (btPad4.pressed()){
    appendLog("Pressing button BUTTON_STOP\n");
    report_btns.press(&btPad4, BUTTON_STOP);
  }
}


void State_main::update_screen(){
  if (pendant.getCurAxisChanged() && (pendant.getIdxCurAxis(true) < 7)){
    sendToScreen ("p0.pic=" + String(AXIS_CODE[ pendant.getIdxCurAxis()].idx_image + 9));
    //appendLog("_curIdxAxis is now %u\n", pendant.getIdxCurAxis());
  }

  if (pendant.getIdxStepMultChanged() && (pendant.getStepMultIdx() > -1) && (pendant.getStepMultIdx() < 11)){  //when 0 -> step not supported
    sendToScreen ("p1.pic=" + String(STEP_MULT_IMAGES[pendant.getStepMultIdx()] + 14));
  }

  //X (or A) pos workspace position
  if (pendant.getAxisPosChanged(0)){
    switch (pendant.getCurAxisWheelMode()){
      case wheel_mode_t::X_DIR:
        sendToScreen ("w0i.val=" + String(pendant.getAxisPos(0).p_int));
        sendToScreen ("w0f.val=" + String(pendant.getAxisPos(0).p_frac));
        break;

      case wheel_mode_t::A_DIR:
        sendToScreen ("w3i.val=" + String(pendant.getAxisPos(0).p_int));
        sendToScreen ("w3f.val=" + String(pendant.getAxisPos(0).p_frac));
        break;
    }
  }
  //X (or A) pos machine position
  if (pendant.getAxisPosChanged(3)){
    switch (pendant.getCurAxisWheelMode()){
      case wheel_mode_t::X_DIR:
        sendToScreen ("m0i.val=" + String(pendant.getAxisPos(3).p_int));
        sendToScreen ("m0f.val=" + String(pendant.getAxisPos(3).p_frac));
        break;

      case wheel_mode_t::A_DIR:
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


uint8_t State_main::getNextIdxStepMult(uint8_t curIdx, int8_t delta){
  if (!delta)
    return curIdx;

  if (delta > 0)
    while (( curIdx < (sizeof(STEP_MULT)/sizeof(STEP_MULT[0]))-1) && delta){
      curIdx++;
      if (STEP_MULT[curIdx].idx_image)
        delta--;
      if (!delta)
        break;
    }

  if (delta < 0)
    while ( (curIdx>1) && delta){
      curIdx--;
      if (STEP_MULT[curIdx].idx_image)
        delta++;
      if (!delta)
        break;
    }

  return curIdx;
}


uint8_t State_main::getNextIdxAxis(uint8_t curIdx, int8_t delta){
  if (!delta)
    return curIdx;
    
  if (delta > 0){
    while (( curIdx < (sizeof(AXIS_CODE)/sizeof(AXIS_CODE[0]))-1) && (delta>0)){
      curIdx++;
      if ((AXIS_CODE[ curIdx].wheel_mode != wheel_mode_t::ADJ_SPINDLE) && (AXIS_CODE[curIdx].wheel_mode != wheel_mode_t::ADJ_FEED))
        delta--;
    }
    //appendLog("+curIdx=%u\n", curIdx);
  }

  if (delta < 0){
    while ( (curIdx>=1) && (delta < 0)){
      curIdx--;
      if ((AXIS_CODE[curIdx].wheel_mode != wheel_mode_t::ADJ_SPINDLE) && (AXIS_CODE[curIdx].wheel_mode != wheel_mode_t::ADJ_FEED))
        delta++;
    }
    //appendLog("-curIdx=%u\n", curIdx);
  }

  return curIdx;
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
  pendant.setAxisFromWheelMode(wheel_mode_t::ADJ_FEED);
  pendant.setReport_wheelMode(wheel_mode_t::ADJ_FEED);//in_report.wheel_mode = wheel_mode_t::ADJ_FEED;
}


void State_override_feed::on_state(){
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());//in_report.wheel = deltaWheel;
  
  #ifdef printDbg
  appendLog("feedOvr: %d\n", deltaWheel);
  #endif

  if (btVert.pressed() or btBleu.pressed()){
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
  if (pendant.getFeedOvrChanged()){
    sendToScreen ("j0.val=" + String((int)(0.8333*pendant.getFeedOvr())));
    appendLog("j0.val=%s\n", String((int)(0.8333*pendant.getFeedOvr())).c_str());
    sendToScreen ("n0.val=" + String(pendant.getFeedOvr()));
    //appendLog(("j0.val=" + String((int)(0.8333*pendant.getFeedOvr())) + "\n").c_str());
    //appendLog (("n0.val=" + String(pendant.getFeedOvr())+ "\n").c_str());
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

  pendant.setAxisFromWheelMode(wheel_mode_t::ADJ_SPINDLE);
  pendant.setReport_wheelMode(wheel_mode_t::ADJ_SPINDLE);//in_report.wheel_mode = wheel_mode_t::ADJ_SPINDLE;
}


void State_override_spindle::on_state(){
  pendant.setReport_wheelSpeed(pendant.getWheelSpeed());//in_report.wheel = 0;

  if (btVert.pressed() || btJaune.pressed()){
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_override_spindle::on_exit(){
  pendant.setAxisFromWheelMode(savedCurAxisWheelMode);
  pendant.setStepMultIdx(savedCurIdxStepMult);
  pendant.setReport_wheelMode(savedCurAxisWheelMode);//in_report.wheel_mode = savedCurAxisWheelMode;
}


void State_override_spindle::update_screen(){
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
  //isBtReady[en_Pad1] = true; 
  #ifdef DBG_FSM
  appendLog("page HOME AXIS\n");
  #endif
  sendToScreen ("page 4");  
}


void State_home_axis::on_state(){
  if (deltaEncLeft) {
    for(int i=0;i<5;i++){
      sendToScreen ("r" + String(i) + ".val=0");
    }
    
    idxCurAxis += deltaEncLeft;
    
    if (idxCurAxis < 0 ){
        idxCurAxis = 0;
    }else if (idxCurAxis > 4){
      idxCurAxis = 4;
    }
    sendToScreen ("r" + String(idxCurAxis) + ".val=1");
  }

  if(btEncLeft.pressed()){
    #ifdef printDbg
    appendLog("Call home axis on %u\n" + QUADRA_TO_STEP(idxAxis));
    #endif
    
    //request homing
    switch(idxCurAxis){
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
        appendLog("Requesting HOME AXIS Z requested\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_Z);
        break;

      case 4:
        appendLog("Requesting HOME AXIS A\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_A);
        break;
    }    
  }

  if (btPad1.pressed()){
    //res = bt_Cancel;
    fsm_cde.set(CDE_MAIN); 
  }

  if (btVert.pressed()){
    //res = bt_Ok;
    //TODO:
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_home_axis::update_screen(){
  #ifdef DBG_FSM
  //appendLog("- home_axis::update_screen\n");
  #endif
}


//*********************************** TouchOff_axis **************************//
void State_touchOff_axis::on_enter(){
  //isBtReady[en_Pad2] = true;
  #ifdef DBG_FSM
  appendLog("page TOUCH OFF AXIS\n");
  #endif
  sendToScreen ("page 3");

  /*switch (in_report.wheel_mode){
    case 1:
      sendToScreen ("t1.pco=63488");
      break;

    case 2:
      sendToScreen ("t1.pco=1184");
      break;

    case 3:
      sendToScreen ("t1.pco=31");
      break;
  }*/
}


void State_touchOff_axis::on_state(){
  if (deltaEncLeft) {
    for(int i=0;i<5;i++){
      sendToScreen ("r" + String(i) + ".val=0");
    }
    
    idxCurAxis += deltaEncLeft;
    
    if (idxCurAxis < 0 ){
        idxCurAxis = 0;
    }else if (idxCurAxis > 4){
      idxCurAxis = 4;
    }
    sendToScreen ("r" + String(idxCurAxis) + ".val=1");
    pendant.setReport_wheelMode((wheel_mode_t)idxCurAxis);//in_report.wheel_mode = idxCurAxis;
  }

  if(btEncLeft.pressed()){
    #ifdef printDbg
    appendLog("Call touchoff on axis %u\n" + idxCurAxis);
    #endif
    
    //Request touchoff for current axis
    switch (idxCurAxis) {
    case 0:
      appendLog("Zero all axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO);
      break;

    case 1:
      appendLog("Zero X axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO_X);
      break;

    case 2:
      appendLog("Zero Y axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO_Y);
      break;

    case 3:
      appendLog("Zero Z axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO_Z);
      break;
    
    default:
      appendLog("Zero A axis\n");
      report_btns.press(&btEncLeft, BUTTON_ZERO_A);
      break;
    }
    
  }

  if (btPad2.pressed()){
    //res = bt_Cancel;
    fsm_cde.set(CDE_MAIN); 
  }

  if (btVert.pressed()){
    //res = bt_Ok;
    //TODO:
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_touchOff_axis::update_screen(){
  #ifdef DBG_FSM
  //appendLog("- touchOff_axis::update_screen\n");
  #endif 
};


//*********************************** Cde_fsm **************************//
cde_fsm Cde_fsm::get(){
  if (getIdx == setIdx){
    return NO_CDE;
  }else{
    getIdx = (getIdx + 1) % NO_CDE;
    //appendLog("get cde[%u]=%u\n", getIdx, cdes[getIdx]);
    return cdes[getIdx];
  }
}


void Cde_fsm::set(cde_fsm cde){
  setIdx = (setIdx + 1) % NO_CDE;
  cdes[setIdx] = cde;
  //appendLog("set cde[%u]=%u\n", setIdx, cdes[setIdx]);
}


/*********************************** Misc *****************************/
