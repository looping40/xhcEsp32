#include "USB.h"
#include "USBHID_HXC04.h"
#include "screens.h"
#include "globals.h"
#include "usb_func.h"

USBHIDXHC04ESP32 Vendor;


static void vendorEventCallback(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data){
  if(event_base == ARDUINO_USB_HID_HXC04_EVENTS){
    arduino_usb_hid_vendor_event_data_t * data = (arduino_usb_hid_vendor_event_data_t*)event_data;
    switch (event_id){
      case ARDUINO_USB_HID_VENDOR_GET_FEATURE_EVENT:
        Serial.printf("HID VENDOR GET FEATURE: len:%u\n", data->len);
        break;

      case ARDUINO_USB_HID_VENDOR_SET_FEATURE_EVENT:
        Serial.printf("HID VENDOR SET FEATURE: len:%u\n", data->len);
        for(uint16_t i=0; i < data->len; i++){
          Serial.printf("0x%02X ",data->buffer);
        }
        Serial.println();
        break;

      case ARDUINO_USB_HID_VENDOR_OUTPUT_EVENT:
        Serial.printf("HID VENDOR OUTPUT: len:%u\n", data->len);
        // for(uint16_t i=0; i<data->len; i++){
        //   Serial.write(Vendor.read());
        // }
        break;
      
      default:
        break;
    }
  }
}

void setup() {  
  Vendor.onEvent(vendorEventCallback);
  Vendor.begin();
  USB.VID( 0x10CE);
  USB.PID( 0xEB6E);
  USB.begin();
}


void loop() {
  uint8_t i = 0;
  uint8_t buff[20] = {0};
  
  while(Vendor.available()){
    Serial.write(Vendor.read());
    buff[i] = Vendor.read();
    i++;
  }

  if (i){
    xhc_recv(buff);
  }

  fsm_task();


}
