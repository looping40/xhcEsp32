#ifndef usb_func_h
#define usb_func_h

#include <arduino.h>

#define WHBxx_MAGIC 0xFDFE 

bool xhc_recv( uint8_t *data );

void xhc_send();

#endif