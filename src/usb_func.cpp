#include "usb_func.h"
#include "globals.h"
#include "log.h"

//#define SHOW_HID_PACKET
#define SHOW_HID_PACKET_RCV

/* recive state machine */
bool xhc_recv( uint8_t *data ){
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
    return false;

  if( (offset+CHUNK_SIZE) > TMP_BUFF_SIZE )
    return false;

  memcpy( &tmp_buff[offset], data, CHUNK_SIZE );
  offset+=CHUNK_SIZE;
  
  #ifdef SHOW_HID_PACKET
  for(int i=0;i<CHUNK_SIZE;i++)
    appendLog("%.2x ", data[i]);
  appendLog("\n");
  #endif
 
  /* we recive all data ? */
  if( offset < sizeof(whb04_out_data) )
    return false;

  magic_found = 0;
  
  memcpy( &out_report, &tmp_buff, sizeof(out_report));

  #ifdef SHOW_HID_PACKET
  appendLog("Receiving: ");
  for(int i=0;i<sizeof(tmp_buff);i++)
    appendLog("%.2x ", tmp_buff[i]);
  appendLog("\n");
  #endif

  return true;
}


void xhc_send( ){  
  // update XOR key
  in_report.xor_day = out_report.day ^ in_report.btn_1;

  //Set button pressed if needed
  in_report.btn_1 = report_btns.get(0);
  in_report.btn_2 = report_btns.get(1);
    
  size_t sent = Vendor.write((const uint8_t*)(&in_report), sizeof(in_report));
  if (sent == sizeof(in_report)){
    //Serial.printf( "Vendor write succeeded(%u)\n", sent);
    #ifdef SHOW_HID_PACKET
    appendLog("Sending: ");
    uint8_t *pInt = (uint8_t*)(&in_report);
    for (uint8_t i=0; i < sizeof(in_report); i++){
        appendLog( "%.2X ", *pInt);
        pInt++;
    }    
    appendLog("\n");
    #endif
  }else{
    appendLog( "Vendor write failled req(%u) != sent(%u)\n", sizeof(in_report), sent);
  }
}

