#include "cde_fsm.h"
#include "log.h"

Cde_fsm fsm_cde;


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


