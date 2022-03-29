#include "usb_func.h"
#include "globals.h"

#ifndef toto

/* recive state machine */
void xhc_recv( uint8_t *data ){
#define TMP_BUFF_SIZE   42
#define CHUNK_SIZE      7
  static int offset = 0;
  static uint8_t magic_found = 0;
  static uint8_t tmp_buff[TMP_BUFF_SIZE];
  
  /* check for magic */
  if( *(uint16_t*)data == WHBxx_MAGIC )
  {
      offset = 0;
      magic_found = 1;
  }
  
  if( !magic_found )
    return;
  
  if( (offset+CHUNK_SIZE) > TMP_BUFF_SIZE )
    return;
  memcpy(  &tmp_buff[offset], data, CHUNK_SIZE );
  offset+=CHUNK_SIZE;
  
  /* we recive all data ? */
  if( offset < sizeof(whb04_out_data) )
    return;

  magic_found = 0;
  
  output_report = *((struct whb04_out_data*)tmp_buff);
  
  /* update XOR key */
  day = output_report.day;
  //Todo: g_render_lcd = 1;
}

#endif