#include "USB.h"
#include "USBHID_HXC04.h"
#include "screens.h"
#include "globals.h"
#include "usb_func.h"
#include "pendant.h"

static bool sendUsbPacket = false;

static void vendorEventCallback(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data){
  //Serial.printf("INO vendorEventCallback %u\n", event_base);
    
  if(event_base == ARDUINO_USB_HID_HXC04_EVENTS){
    arduino_usb_hid_vendor_event_data_t * data = (arduino_usb_hid_vendor_event_data_t*)event_data;
    switch (event_id){
      case ARDUINO_USB_HID_VENDOR_GET_FEATURE_EVENT:
        //ca fonctionne ici "Get report 4"
        Serial.printf("HID VENDOR GET FEATURE: len:%u\n", data->len);
        for (int i=0;i < data->len;i++){
          Serial.printf("0x%.2x ", data->buffer[i]);
        }
        Serial.println();
        break;

      case ARDUINO_USB_HID_VENDOR_SET_FEATURE_EVENT:
        //log_d("vendorEventCallback->");
        if (xhc_recv( const_cast<uint8_t*>(data->buffer) ))
          pendant.update();
          sendUsbPacket = true;
        //log_d("vendorEventCallback<-");
        
        /*Serial.printf("HID VENDOR SET FEATURE: len:%u\n", data->len);
        for(uint16_t i=0; i<data->len; i++){
          Serial.printf("0x%.2X ",data->buffer[i]);
        }
        Serial.println();*/
        break;

      case ARDUINO_USB_HID_VENDOR_OUTPUT_EVENT:
        Serial.printf("HID VENDOR OUTPUT: len:%u\n", data->len);
         for(uint16_t i=0; i<data->len; i++){
           Serial.write(Vendor.read());
         }
        break;
      
      default:
        break;
    }
  }
}

void print_screen(){
  Serial.printf( "magic:%.2X\n", output_report.magic);
  Serial.printf( "day:%u\n", output_report.day);
  Serial.printf( "feedrate_ovr:%u\n", output_report.feedrate_ovr );
  Serial.printf( "sspeed_ovr: %u\n", output_report.sspeed_ovr );  
  Serial.printf( "feedrate: %u\n", output_report.feedrate );
  Serial.printf( "sspeed: %u\n", output_report.sspeed );
  Serial.printf( "step_mul: %u\n", output_report.step_mul );
  Serial.printf( "state: %u\n", output_report.state );

  for (uint8_t i=0; i < 6; i++){
    Serial.printf("pos[%u]: %u.%u\n", i, output_report.pos[i].p_int, output_report.pos[i].p_frac);
  }

  Serial.println();
}


void setup() {  
  Vendor.onEvent(vendorEventCallback);
  Vendor.begin();

  USB.usbVersion(0x0110);
  USB.usbClass(0);
  USB.usbSubClass(0);
  USB.usbProtocol(0);
  USB.VID(0x10CE);
  USB.PID(0xEB70);
  USB.usbProtocol(0);
  USB.firmwareVersion(0);
  USB.manufacturerName("Nicolas");
  USB.productName("Xhc04");
  USB.serialNumber("12345");
  USB.usbPower(0x64);
  USB.begin();
}


void loop() {    
  long newWheel = encWheel.read();
  deltaWheel = newWheel - oldWheelPos;
  oldWheelPos = newWheel;  
  
  long newEncLeft = encLeft.read();
  deltaEncLeft = newEncLeft - oldEncLeft;
  oldEncLeft = newEncLeft;

  long newEncRight = encRight.read();
  deltaEncRight = newEncRight - oldEncRight;
  oldEncRight = newEncRight;

  if( sendUsbPacket){
    //update_screen();

    xhc_send();

    sendUsbPacket = 0;
  }

  fsm_task();
}
