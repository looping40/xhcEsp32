#pragma once
#include <Arduino.h>



typedef void (*TOnLog) (String logstr);

void setLogCallback(TOnLog myLogger);


void appendLog(const char *format, ...);