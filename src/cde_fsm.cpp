#include "cde_fsm.h"
#include "log.h"

Cde_fsm fsm_cde;


//*********************************** Cde_fsm **************************//
cdeFsm_en Cde_fsm::get(){
  if (getIdx == setIdx){
    return CDE_NONE;
  }else{
    getIdx = (getIdx + 1) % CDE_NONE;
    //appendLog("get cde[%u]=%u\n", getIdx, cdes[getIdx]);
    return cdes[getIdx];
  }
}


void Cde_fsm::set(cdeFsm_en cde){
  setIdx = (setIdx + 1) % CDE_NONE;
  cdes[setIdx] = cde;
  //appendLog("set cde[%u]=%u\n", setIdx, cdes[setIdx]);
}


