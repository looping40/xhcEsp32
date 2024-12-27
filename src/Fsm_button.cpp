#include "Fsm_button.h"
#include "log.h"

State_btn_init state_btn_init;
State_btn_pushed state_btn_pushed;
State_btn_released state_btn_released;
State_btn_done state_btn_done;

Fsm_Button fsmButton(&state_btn_init);

#define TIME_PUSHED 100
#define TIME_RELEASED 100


//*********************************** Fsm_Button **************************//
Fsm_Button::Fsm_Button(State* initial_state) : Fsm(initial_state){
    add_transition(&state_btn_init, &state_btn_pushed, CDE_PUSH, NULL);
    add_timed_transition(&state_btn_pushed, &state_btn_released, TIME_PUSHED, NULL);
    add_timed_transition(&state_btn_released, &state_btn_done, TIME_PUSHED, NULL);
    add_transition(&state_btn_done, &state_btn_init, CDE_RESET, NULL);
    
    state_btn_released.setKeyCode(&this->_keyCode);
}


void Fsm_Button::press(uint8_t value){
    if (value != _keyCode){
        _keyCode = value;
        trigger(CDE_PUSH);
    }
}


bool Fsm_Button::released(){
    if(getCurrentState() == &state_btn_done){
        trigger(CDE_RESET);
        return true;
    }
    
    return false;
}


//*********************************** State_released **************************//
void State_btn_released::setKeyCode(uint8_t* pkeyCode){
    _pValue = pkeyCode;
}


void State_btn_released::on_enter(){
    if (_pValue)
        *_pValue = 0;    
}
