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
  Serial.begin(115200); 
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
                     CDE_TOUCHOFF_AXIS,
                     NULL);

  fsmScreen.add_transition(&state_touchOff_axis, &state_main,
                     CDE_MAIN,
                     NULL);                                       

  memset(&cfg,'\0',sizeof(cfg));
  cfg.feedOvr = 400;
  cfg.spindleOvr = 400;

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
}

void State_main::on_state(){
  //Manage axis selection
  pendant.setAxisFromEncoder(getNextIdxAxis(pendant.getIdxCurAxis(), deltaEncLeft));
  in_report.wheel_mode = pendant.getCurAxisCode();

  //Manage step multiplier
  pendant.setStepMultiplier(out_report.step_mul);
  if (!idxTargetStepMult)
    idxTargetStepMult = pendant.getIdxStepMult();   //init
  else
    idxTargetStepMult = getNextIdxStepMult(idxTargetStepMult, QUADRA_TO_STEP(deltaEncRight));

  if(idxTargetStepMult >  pendant.getIdxStepMult()){
    //appendLog("+idxTargetStepMult=%d  linuxcnc=%d\n", idxTargetStepMult, pendant.getIdxStepMult());
    if(report_btns.press(&fsmButton, BUTTON_STEP_UP)){
      appendLog("Pressed BUTTON_STEP_UP\n");
    }
  }
  if (idxTargetStepMult < pendant.getIdxStepMult() ){
    //appendLog("-idxTargetStepMult=%d  linuxcnc=%d\n", idxTargetStepMult, pendant.getIdxStepMult());
    if(report_btns.press(&fsmButton, BUTTON_STEP_DOWN)){
      appendLog("Pressed BUTTON_STEP_DOWN\n");
    }
  } 

  //Manage wheel
  in_report.wheel = deltaWheel;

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
    if (pendant.getIdxCurAxis()){
      appendLog("requesting TOUCHOFF_AXIS\n");
      fsm_cde.set(CDE_TOUCHOFF_AXIS);
    }else{
      //Show message : "select axis to zero"
      sendToScreen("vis t12,1");
      sendToScreen("ti0.en=1");
      appendLog("Select axis for TOUCHOFF\n");
    }
  }
  
  if (btPad3.pressed()){
    appendLog("Pressing button BUTTON_START_PAUSE\n");
    report_btns.press(&btPad3, BUTTON_START_PAUSE);
  }
  
  if (btPad4.pressed()){
    appendLog("Pressing button BUTTON_HOME\n");
    report_btns.press(&btPad4, BUTTON_HOME);
  }
}


void State_main::update_screen(){
  if (pendant.getCurAxisChanged()){
    sendToScreen ("p0.pic=" + String(pendant.getIdxCurAxis() + 9));
    //appendLog("curIdxAxis is now %u\n", pendant.getIdxCurAxis());
  }

  if (pendant.getIdxStepMult()){  //when 0 -> step not supported
    sendToScreen ("p1.pic=" + String(pendant.getIdxStepMult() + 14-1));
  }

  //X pos workspace position
  if (pendant.getAxisPosChanged(0)){
    sendToScreen ("w0i.val=" + String(pendant.getAxisPos(0).p_int));
    sendToScreen ("w0f.val=" + String(pendant.getAxisPos(0).p_frac));
  }
  //X pos machine position
  if (pendant.getAxisPosChanged(3)){
    sendToScreen ("m0i.val=" + String(pendant.getAxisPos(3).p_int));
    sendToScreen ("m0f.val=" + String(pendant.getAxisPos(3).p_frac));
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
    sendToScreen ("w1i.val=" + String(pendant.getAxisPos(2).p_int));
    sendToScreen ("w1f.val=" + String(pendant.getAxisPos(2).p_frac));
  }
  //Z pos machine position
  if (pendant.getAxisPosChanged(5)){
    sendToScreen ("m1i.val=" + String(pendant.getAxisPos(5).p_int));
    sendToScreen ("m1f.val=" + String(pendant.getAxisPos(5).p_frac));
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
    while (( curIdx < STEP_TO_QUADRA(sizeof(AXIS_CODE)/sizeof(AXIS_CODE[0]))-1) && (delta>0)){
      curIdx += 4;
      if ((AXIS_CODE[ QUADRA_TO_STEP(curIdx)] != wheel_mode_t::ADJ_SPINDLE) && (AXIS_CODE[QUADRA_TO_STEP(curIdx)] != wheel_mode_t::ADJ_FEED))
        delta -= 4;
    }
    //appendLog("+curIdx=%u\n", curIdx);
  }

  if (delta < 0){
    while ( (curIdx>=4) && (delta < 0)){
      curIdx -= 4;
      if ((AXIS_CODE[QUADRA_TO_STEP(curIdx)] != wheel_mode_t::ADJ_SPINDLE) && (AXIS_CODE[QUADRA_TO_STEP(curIdx)] != wheel_mode_t::ADJ_FEED))
        delta += 4;
    }
    //appendLog("-curIdx=%u\n", curIdx);
  }

  return curIdx;
}


//*********************************** Override feed **************************//
void State_override_feed::on_enter(){
  //isBtReady[en_Bleu] = false;
  #ifdef DBG_FSM
  appendLog("page OVERRIDE_FEED\n");
  #endif
  sendToScreen ("page 1");
  sendToScreen ("j0.val=" + String(pendant.getFeedOvr()));
  sendToScreen ("n0.val=" + String(pendant.getFeedOvr()));
  sendToScreen ("feed.val=" + String(pendant.getFeed()));

  in_report.wheel_mode = wheel_mode_t::ADJ_FEED;
}


void State_override_feed::on_state(){
  in_report.wheel = deltaWheel;

  #ifdef printDbg
  appendLog("feedOvr: %d\n", deltaWheel);
  #endif

  if (btVert.pressed() or btBleu.pressed()){
    //res = bt_Cancel;
    fsm_cde.set(CDE_MAIN); 
  }
}


void State_override_feed::update_screen(){
  if (pendant.getFeedOvrChanged()){
    sendToScreen ("j0.val=" + String(pendant.getFeedOvr()));
    sendToScreen ("n0.val=" + String(pendant.getFeedOvr()));  
  }

  if(pendant.getFeedChanged()){    
    sendToScreen ("feed.val=" + String(pendant.getFeed()));
  }
}



//*********************************** Override spindle **************************//
void State_override_spindle::on_enter(){
  //isBtReady[en_Jaune] = false;
  #ifdef DBG_FSM
  appendLog("page OVERRIDE SPINDLE\n");
  #endif
  sendToScreen ("page 2");
  sendToScreen ("j0.val=" + String(pendant.getSpeedOvr()));
  sendToScreen ("n0.val=" + String(pendant.getSpeedOvr()));
  sendToScreen ("rpm.val=" + String(pendant.getRpm()));
  
  in_report.wheel_mode = wheel_mode_t::ADJ_SPINDLE;
}

void State_override_spindle::on_state(){
  in_report.wheel = 0;
  if (deltaWheel) {
    pendant.setSpeedOvr(deltaWheel);
    in_report.wheel = deltaWheel;

    cfg.spindleOvr += deltaWheel;

    if (cfg.spindleOvr <0 ){
      cfg.spindleOvr = 0;
    }else if (cfg.spindleOvr > 400){
      cfg.spindleOvr = 400;
    }

    #ifdef printDbg
    appendLog("spindleOvr: %d\n", deltaWheel);
    #endif
    
    //sendToScreen ("j0.val=" + String(cfg.spindleOvr>>2));
    //sendToScreen ("n0.val=" + String(cfg.spindleOvr>>2));
  }   

  if (btJaune.released()){
    //isBtReady[en_Jaune] = true;
    //Serial.println("ready");
  }

  //if(isBtReady[en_Vert]){ 
    if (btVert.pressed()){
      //res = bt_Ok;
      fsm_cde.set(CDE_MAIN); 
    }

    if (btJaune.pressed()){
      //res = bt_Cancel;
      fsm_cde.set(CDE_MAIN); 
    }
  //}  
}


void State_override_spindle::update_screen(){
  if (pendant.getSpeedOvrChanged()){
    sendToScreen ("j0.val=" + String(pendant.getSpeedOvr()));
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
    }else if (idxCurAxis > STEP_TO_QUADRA(4)){
      idxCurAxis = STEP_TO_QUADRA(4);
    }
    sendToScreen ("r" + String(QUADRA_TO_STEP(idxCurAxis)) + ".val=1");
  }

  if(btEncLeft.pressed()){
    #ifdef printDbg
    Serial.println("Call home axis on " + String(QUADRA_TO_STEP(idxAxis)));
    #endif
    
    //request homing
    switch(QUADRA_TO_STEP(idxCurAxis)){
      case 0:
        report_btns.press(&btEncLeft, BUTTON_HOME);
        appendLog("HOME AXIS All requested\n");
        break;

      case 1:
        report_btns.press(&btEncLeft, BUTTON_HOME_X);
        appendLog("HOME AXIS X requested\n");
        break;

      case 2:
        report_btns.press(&btEncLeft, BUTTON_HOME_Y);
        appendLog("HOME AXIS Y requested\n");
        break;

      case 3:
        report_btns.press(&btEncLeft, BUTTON_HOME_Z);
        appendLog("HOME AXIS Z requested\n");
        break;

      case 4:
        appendLog("HOME AXIS A requested\n");
        report_btns.press(&btEncLeft, BUTTON_HOME_A);
        break;
    }    
  }

  /*if(btEncLeft.released() && !isBtReady[en_EncLeft]){
     isBtReady[en_EncLeft] = true; 
  }

  if (btPad1.released()){
    isBtReady[en_Pad1] = true;
    //Serial.println("ready");
  }*/

  //if(isBtReady[en_Pad1]){
    if (btPad1.pressed()){
      //res = bt_Cancel;
      fsm_cde.set(CDE_MAIN); 
    }

    if (btVert.pressed()){
      //res = bt_Ok;
      //TODO:
      fsm_cde.set(CDE_MAIN); 
    }
  //}  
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
  sendToScreen ("p0.pic=" + String((cfg.curAxis >> 2) + 9));  
  sendToScreen ("p1.pic=" + String((cfg.curStepSize >> 2) + 14));
  sendToScreen ("t1.txt=\"" + AXIS[cfg.curAxis >> 2] + ":\"");
  sendToScreen ("t6.txt=\"" + AXIS[cfg.curAxis >> 2] + ":\"");
  sendToScreen ("t5.txt=\"" + COORD_SYS[cfg.curCoordSys >> 2] + "\"");   
  sendToScreen ("n0.val=" + String((int)(cfg.offset[(cfg.curAxis >> 2)-1]/4))); 
  int fract = abs(fmod(cfg.offset[(cfg.curAxis >> 2)-1]/4,1)*1000);
  sendToScreen ("n1.val=" + String(fract));
  
  switch (cfg.curAxis >> 2){
    case 1:
      sendToScreen ("t1.pco=63488");
      break;

    case 2:
      sendToScreen ("t1.pco=1184");
      break;

    case 3:
      sendToScreen ("t1.pco=31");
      break;
  }
}

void State_touchOff_axis::on_state(){
  int8_t detaCoord = 0;
  /*if (btPad3.pressed()) {
    if( isBtReady[en_Pad3]){
      detaCoord = -1;
      isBtReady[en_Pad3] = false;
    }
  }else{
    isBtReady[en_Pad3] = true;
  }

  if (btPad4.pressed()) {
    if( isBtReady[en_Pad4]){
      detaCoord = 1;
      isBtReady[en_Pad4] = false;
    }
  }else{
    isBtReady[en_Pad4] = true;
  }*/

  if( btPad3.pressed()){
      detaCoord = -1;
  }

  if( btPad4.pressed()){
      detaCoord = 1;
  }

  if(detaCoord){
    cfg.curCoordSys += detaCoord;
    if(cfg.curCoordSys < 0){
      cfg.curCoordSys = 0;  
    }else if (cfg.curCoordSys > MAX_CUR_COORD){
      cfg.curCoordSys = MAX_CUR_COORD;
    }
    sendToScreen ("t5.txt=\"" + COORD_SYS[cfg.curCoordSys] + "\"");
  }

  if(deltaEncRight){
    cfg.curStepSize += deltaEncRight;
    if(cfg.curStepSize < 0){
      cfg.curStepSize = 0;  
    }else if (cfg.curStepSize > MAX_CUR_STEP){
      cfg.curStepSize = MAX_CUR_STEP;
    }
    sendToScreen ("p1.pic=" + String((cfg.curStepSize >> 2) + 14));    
  }

  if (deltaWheel) {
      cfg.offset[(cfg.curAxis >> 2)-1] += deltaWheel * STEPS[cfg.curStepSize >> 2];
      int fract = abs(fmod(cfg.offset[(cfg.curAxis >> 2)-1]/4,1)*1000);     
      sendToScreen ("n0.val=" + String((int)(cfg.offset[(cfg.curAxis >> 2)-1]/4))); 
      sendToScreen ("n1.val=" + String(fract));
      #ifdef printDbg
      Serial.print("Offset:");
      Serial.println(cfg.offset[(cfg.curAxis >> 2)-1] / 4);
      #endif      
  }

  if(btEncLeft.pressed()){
    //isBtReady[en_EncLeft] = false; 
    #ifdef printDbg
    Serial.println("Call touchoff on " + String(cfg.home_axis >> 2) + " with " + String(cfg.offset[(cfg.curAxis >> 2)-1] / 4));
    #endif
    
    //TODO:  **request touchoff for current axis
  }

  /*if(btEncLeft.released() && !isBtReady[en_EncLeft]){
     isBtReady[en_EncLeft] = true; 
  }

  if (btPad2.released()){
      isBtReady[en_Pad2] = true;
      //Serial.println("ready");
    }*/

    //if(isBtReady[en_Pad2]){
      if (btPad2.pressed()){
        //res = bt_Cancel;
        fsm_cde.set(CDE_MAIN); 
      }
  
      if (btVert.pressed()){
        //res = bt_Ok;
        //TODO:
        fsm_cde.set(CDE_MAIN); 
      }
    //}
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
