#include "usb_func.h"
#include "globals.h"


/* recive state machine */
void xhc_recv( uint8_t *data ){
#define TMP_BUFF_SIZE   42
#define CHUNK_SIZE      7
  static int offset = 0;
  static uint8_t magic_found = 0;
  static uint8_t tmp_buff[TMP_BUFF_SIZE];
  
  /* check for magic */
  if( *(uint16_t*)data == WHBxx_MAGIC ){
      offset = 0;
      magic_found = 1;
  }
  
  if( !magic_found )
    return;

  //Serial.println("Magic found");
  
  if( (offset+CHUNK_SIZE) > TMP_BUFF_SIZE )
    return;

  memcpy(  &tmp_buff[offset], data, CHUNK_SIZE );
  offset+=CHUNK_SIZE;
  
  //Serial.println("bloc appended");

  /* we recive all data ? */
  if( offset < sizeof(whb04_out_data) )
    return;

  magic_found = 0;
  //Serial.println("out report complete");
  
  output_report = *((struct whb04_out_data*)tmp_buff);
  
  /* update XOR key */
  day = output_report.day;
  g_render_lcd = 1;
}


void xhc_send( ){
  in_report.btn_1 = 0;
  in_report.btn_2 = 0;
  
  in_report.wheel = 0;        //nico encoder_val;
  in_report.wheel_mode = 0;   //nico rotary_pos;
  
  in_report.xor_day = day ^ in_report.btn_1;  
    
  size_t sent = Vendor.write(const_cast<uint8_t*>(&in_report.btn_1), sizeof(in_report));
  if (sent == sizeof(in_report)){
    //Serial.printf( "Vendor write succeeded(%u)\n", sent);
    /*Serial.print("Buff:");
    uint8_t *pInt = const_cast<uint8_t*>(&in_report.btn_1);
    for (uint8_t i=0; i < sizeof(in_report); i++){
        Serial.printf( "%.2X ", *pInt);
        pInt++;
    }
    Serial.println();*/
  }else{
    Serial.printf( "Vendor write failled req(%u) != sent(%u)\n", sizeof(in_report), sent);
  }
}

