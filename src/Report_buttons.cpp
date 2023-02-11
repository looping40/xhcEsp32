#include "Report_buttons.h"
#include "log.h"


Report_buttons::Report_buttons(){

}


bool Report_buttons::press(uint8_t keyCode){
  for (uint8_t i=0; i<sizeof(buff); i++){
    if (!buff[i]){
      buff[i] = keyCode;
      appendLog("Pressed[%u]@%u\n", keyCode, i);
      return true;
    }
  }
  return false;
}


bool Report_buttons::release(uint8_t keyCode){
  for (uint8_t i=0; i<sizeof(buff); i++){
    if (buff[i] == keyCode){
      buff[i] = 0;
      appendLog("Release[%u]@%u\n", keyCode, i);
      return true; 
    }
  }
  return false;
}


uint8_t* Report_buttons::get(){
  return buff;
}
