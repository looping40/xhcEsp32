
#include <Arduino.h>

#include "log.h"
#include "toolbar.h"
#include "cde_fsm.h"
#include "pendant.h"

const toolbarItem_t toolbar_0[4] = {
  {.idx_image=4, .fsm_cde=cde_fsm::CDE_GOTO_ZERO_AXIS, .button=0},
  {.idx_image=5, .fsm_cde=cde_fsm::CDE_SET_ZERO_AXIS, .button=0},
  {.idx_image=6, .fsm_cde=cde_fsm::NO_CDE, .button=BUTTON_START_PAUSE},
  {.idx_image=5, .fsm_cde=cde_fsm::NO_CDE, .button=BUTTON_STOP}
};

const toolbarItem_t toolbar_1[4] = {
  {.idx_image=4, .fsm_cde=cde_fsm::CDE_GOTO_ZERO_AXIS, .button=0},
  {.idx_image=5, .fsm_cde=cde_fsm::CDE_SET_ZERO_AXIS, .button=0},
  {.idx_image=6, .fsm_cde=cde_fsm::NO_CDE, .button=BUTTON_START_PAUSE},
  {.idx_image=5, .fsm_cde=cde_fsm::NO_CDE, .button=BUTTON_STOP}
};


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


//***************************** State_toolbar_0 **************************//
void State_toolbar_0::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_0::on_enter\n");
  #endif

  sendToScreen ("b0.pic=4"); sendToScreen ("b0.pic2=4");
  sendToScreen ("b1.pic=5"); sendToScreen ("b1.pic2=5");
  sendToScreen ("b2.pic=6"); sendToScreen ("b2.pic2=6");
  sendToScreen ("b3.pic=8"); sendToScreen ("b3.pic2=8");
}


void State_toolbar_0::on_state(){ 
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
    //Request SetZero for current axis
    appendLog("requesting SET ZERO AXIS\n");
    fsm_cde.set(CDE_SET_ZERO_AXIS);

    //Request GotoZero for current axis
    //appendLog("requesting GOTO ZERO AXIS\n");
    //fsm_cde.set(CDE_GOTO_ZERO_AXIS);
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


//***************************** State_toolbar_2 **************************//
void State_toolbar_1::on_enter(){
  #ifdef DBG_FSM
  appendLog("State_toolbar_2::on_enter\n");
  #endif

  sendToScreen ("b0.pic=19"); sendToScreen ("b0.pic2=19");
  sendToScreen ("b1.pic=20"); sendToScreen ("b1.pic2=20");
  sendToScreen ("b2.pic=21"); sendToScreen ("b2.pic2=21");
  sendToScreen ("b3.pic=21"); sendToScreen ("b3.pic2=21");
}

void State_toolbar_1::on_state(){
}
