
#include <Arduino.h>

#include "log.h"
#include "toolbar.h"
#include "cde_fsm.h"
#include "pendant.h"


State_toolbar_init state_toolbar_init;
State_toolbar_idle state_toolbar_idle;
State_toolbar_0 state_toolbar_0;
State_toolbar_1 state_toolbar_1;
Fsm_toolbar fsmToolbar(&state_toolbar_init);

#define DBG_FSM

/*********************************** Fsm_toolbar *****************************/
Fsm_toolbar::Fsm_toolbar(State* initial_state) : Fsm(initial_state){
  #ifdef DBG_FSM
  appendLog("Fsm_toolbar::Fsm_toolbar with initial_state %p\n", initial_state);
  #endif
}


//***************************** State_toolbar_init **************************//
void State_toolbar_init::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_init::on_enter\n");
  #endif
  
  fsmToolbar.add_transition(&state_toolbar_init, &state_toolbar_idle,
                     CDE_TB_IDLE,
                     NULL);

  fsmToolbar.add_transition(&state_toolbar_idle, &state_toolbar_0,
                     CDE_TB_0,
                     NULL);

  fsmToolbar.add_transition(&state_toolbar_idle, &state_toolbar_1,
                     CDE_TB_1,
                     NULL);

  fsmToolbar.add_transition(&state_toolbar_1, &state_toolbar_0,
                     CDE_TB_0,
                     NULL);

  fsmToolbar.add_transition(&state_toolbar_0, &state_toolbar_1,
                     CDE_TB_1,
                     NULL);
                    
    fsmToolbar.add_transition(&state_toolbar_0, &state_toolbar_idle,
                     CDE_TB_IDLE,
                     NULL);

  fsmToolbar.add_transition(&state_toolbar_1, &state_toolbar_idle,
                     CDE_TB_IDLE,
                     NULL);

  fsm_cde.set( CDE_TB_IDLE );

  #ifdef DBG_FSM
  appendLog("State_toolbar_init::on_enter done\n");
  #endif
}


//***************************** State_toolbar_idle **************************//
void State_toolbar_idle::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_idle::on_enter\n");
  #endif
}


//***************************** State_toolbar_btn  ****************************//
void State_toolbar_btn::manage_buttons(toolbar4* aToolbar){
  for(uint8_t i=0;i<4;i++){
    if(aToolbar[i]->btn->pressed()){
      if (aToolbar[i]->keyCode != buttonCode_en::BUTTON_NOT_USED){
        report_btns.press(&btPad3, aToolbar[i]->keyCode);
        appendLog("Pressing button (0x%.2X)\n", aToolbar[i]->keyCode);
      }

      if (aToolbar[i]->fsm_cde != cdeFsm_en::CDE_NONE){
        fsm_cde.set(aToolbar[i]->fsm_cde);
        appendLog("Requesting Fsm command(%u)\n", aToolbar[i]->fsm_cde);
      }
    }
  }
}


//***************************** State_toolbar_0 **************************//
void State_toolbar_0::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_0::on_enter\n");
  #endif

  /*sendToScreen ("b0.pic=4"); sendToScreen ("b0.pic2=4");
  sendToScreen ("b1.pic=5"); sendToScreen ("b1.pic2=5");
  sendToScreen ("b2.pic=6"); sendToScreen ("b2.pic2=6");
  sendToScreen ("b3.pic=8"); sendToScreen ("b3.pic2=8");*/

  for(uint8_t i=0;i<4;i++){
    sendToScreen ("b0.pic=" + String(toolbar[i].idx_image));
    sendToScreen ("b0.pic2=" + String(toolbar[i].idx_image));
  }
}


void State_toolbar_0::on_state(){ 
  manage_buttons(&toolbar);//State_toolbar_btn::on_state();

  if (btBleu.pressed()){
    appendLog("requesting OVERRIDE_FEED\n");
    fsm_cde.set(cdeFsm_en::CDE_OVERRIDE_FEED);
  } else if (btJaune.pressed()){
    appendLog("requesting OVERRIDE_SPINDLE\n");
    fsm_cde.set(cdeFsm_en::CDE_OVERRIDE_SPINDLE);
  }
}


//***************************** State_toolbar_2 **************************//
void State_toolbar_1::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_2::on_enter\n");
  #endif

  /*sendToScreen ("b0.pic=19"); sendToScreen ("b0.pic2=19");
  sendToScreen ("b1.pic=20"); sendToScreen ("b1.pic2=20");
  sendToScreen ("b2.pic=21"); sendToScreen ("b2.pic2=21");
  sendToScreen ("b3.pic=21"); sendToScreen ("b3.pic2=21");*/
  for(uint8_t i=0;i<4;i++){
    sendToScreen ("b0.pic=" + String(toolbar[i].idx_image));
    sendToScreen ("b0.pic2=" + String(toolbar[i].idx_image));
  }
}


void State_toolbar_1::on_state(){
  manage_buttons(&toolbar);//State_toolbar_btn::on_state();
  
  if (btBleu.pressed()){
    appendLog("requesting OVERRIDE_FEED\n");
    fsm_cde.set(cdeFsm_en::CDE_OVERRIDE_FEED);
  } else if (btJaune.pressed()){
    appendLog("requesting OVERRIDE_SPINDLE\n");
    fsm_cde.set(cdeFsm_en::CDE_OVERRIDE_SPINDLE);
  }
}
