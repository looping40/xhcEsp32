#include "log.h"


static char line[80];


TOnLog _onLog_ = nullptr;

void setLogCallback(TOnLog myLogger){
  _onLog_ = myLogger;
}

void appendLog(const char *format, ...){
  va_list args;
  va_start(args, format);
  vsnprintf(line, sizeof(line), format, args);
  va_end(args);
  
  Serial.print(line);
  
  if ( _onLog_ != nullptr){
    (*_onLog_)(String(line));
  }
}