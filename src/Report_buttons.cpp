#include "Report_buttons.h"
#include "log.h"


Report_buttons::Report_buttons(){
}


bool Report_buttons::press(T_ButtonCode key){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if (!_keys[i].keyCode){
      _keys[i].btn = key.btn;
      _keys[i].keyCode = key.keyCode;
      appendLog("Pressed[%u]@%u\n", key.keyCode, i);
      return true;
    }
  }
  return false;
}

bool Report_buttons::release(T_ButtonCode* key){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if (_keys[i].keyCode == key->keyCode){
      _keys[i].btn = NULL;
      _keys[i].keyCode = 0;
      appendLog("Release[%u]@%u\n", key->keyCode, i);
      return true; 
    }
  }
  return false;
}

void Report_buttons::release_keys(){
  for (uint8_t i=0; i<NB_KEYS; i++){
    if ((_keys[i].btn)  && (_keys[i].btn->released())){
      release(&_keys[i]);
    }
  }
}

uint8_t Report_buttons::getKeyCode(uint8_t idx){
  return _keys[idx].keyCode;
}
