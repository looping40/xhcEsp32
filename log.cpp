#include "log.h"





/*TOnLog _onLog_ = nullptr;

void setLogCallback(TOnLog myLogger){
  _onLog_ = myLogger;
}*/

void appendLog(const char *format, ...){
    //if ( _onLog_ != nullptr){
      register /*static*/ char line[80];
      va_list args;
      va_start(args, format);
      int len = vsnprintf(line, sizeof(line), format, args);
      va_end(args);

      //(*_onLog_)(String(line));
      Serial.print(line);
    //}
}