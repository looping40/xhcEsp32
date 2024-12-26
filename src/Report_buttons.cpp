#include "Report_buttons.h"
#include "globals.h"
#include "log.h"


//*********************************** KeyCode_Button **************************//
KeyCode_Button::KeyCode_Button(int pin) : Button(pin, 300){
}

void KeyCode_Button::setKeyCode(uint8_t newKeyCode){
  _keyCode = newKeyCode;
}

uint8_t KeyCode_Button::getKeyCode(){
  return _keyCode;
}


//*********************************** Report_buttons **************************//
Report_buttons::Report_buttons(){}


bool Report_buttons::press(KeyCode_Button* key, uint8_t keyCode){
  key->setKeyCode(keyCode);

  for (uint8_t i=0; i<NB_KEYS; i++){
    if ((keyCode == BUTTON_ESTOP) || ((_keys[i].btn == nullptr) && (_keys[i].fsmBtn == nullptr ))){
      _keys[i].btn = key;
      //appendLog("Pressed[%u]@0x%.2x\n", i, key->getKeyCode());
      return true;
    }
  }
  appendLog("Failed to press 0x%.2x\n", keyCode);
  return false;
}


bool Report_buttons::press(Fsm_Button* fsmKey, uint8_t keyCode){
 for (uint8_t i=0; i<NB_KEYS; i++){
    if (fsmKey == _keys[i].fsmBtn){ //Same key already pressed
      break;                        //do not take the second slot but exit
    }

    if ((_keys[i].btn == nullptr) && (_keys[i].fsmBtn == nullptr) ){
      _keys[i].fsmBtn = fsmKey;
      fsmKey->press(keyCode);
      //appendLog("Pressed[%u]@0x%.2x\n",i , fsmKey->getKeyCode());
      return true;
    }
 }
 return false;
}


bool Report_buttons::release(KeyCode_Button* key){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if (_keys[i].btn == key){
      _keys[i].btn = nullptr;
      //appendLog("Release[%u]@0x%.2x\n", i, key->getKeyCode());
      return true; 
    }
  }
  return false;
}


bool Report_buttons::release(Fsm_Button* fsmKey){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if (_keys[i].fsmBtn == fsmKey){
      _keys[i].fsmBtn = nullptr;
      //appendLog("Release[%u]@0x%x\n", i, fsmKey->getKeyCode());
      return true; 
    }
  }
  return false;
}


void Report_buttons::release_keys(){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if ((_keys[i].btn != nullptr)  && (_keys[i].btn->released())){
      release(_keys[i].btn);
    }

    if ((_keys[i].fsmBtn != nullptr) && (_keys[i].fsmBtn->released())){
      release(_keys[i].fsmBtn);
    }
  }
}





uint8_t Report_buttons::get(uint8_t idx){
  if (_keys[idx].btn != nullptr)
    return _keys[idx].btn->getKeyCode();
  
  if(_keys[idx].fsmBtn != nullptr)
    return _keys[idx].fsmBtn->getKeyCode();

  return 0;
}

