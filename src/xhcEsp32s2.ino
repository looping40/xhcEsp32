#include "USB.h"
#include "USBHID_HXC04.h"
#include "screens.h"
#include "globals.h"
#include "usb_func.h"
#include "pendant.h"
#include "log.h"

static bool sendUsbPacket = false;

static void vendorEventCallback(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data){
  //Serial.printf("INO vendorEventCallback %u\n", event_base);
    
  if(event_base == ARDUINO_USB_HID_HXC04_EVENTS){
    arduino_usb_hid_vendor_event_data_t * data = (arduino_usb_hid_vendor_event_data_t*)event_data;
    switch (event_id){
      case ARDUINO_USB_HID_VENDOR_GET_FEATURE_EVENT:
        //ca fonctionne ici "Get report 4"
        //Serial.printf("HID VENDOR GET FEATURE: len:%u\n", data->len);
        /*for (int i=0;i < data->len;i++){
          Serial.printf("0x%.2x ", data->buffer[i]);
        }
        Serial.println();*/
        break;

      case ARDUINO_USB_HID_VENDOR_SET_FEATURE_EVENT:
        //log_d("vendorEventCallback->");
        if (xhc_recv( (uint8_t *)(data->buffer) )){
          pendant.update();
          sendUsbPacket = true;
          //log_d("vendorEventCallback<-");
        }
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

void print_values(){
  appendLog("\nwhb04_out_data\n");
  appendLog("magic:0x%Lx\n", out_report.magic);
  appendLog("day:%u\n", out_report.day);
  for(uint8_t i=0;i<6;i++){
    appendLog("pos[%u]:%ld,%ld\n", i, pendant.getAxisPos(i).p_int, pendant.getAxisPos(i).p_frac); 
  }
  appendLog("feedrate_ovr:%lu\n",  out_report.feedrate_ovr);
  appendLog("sspeed_ovr:%lu\n",  out_report.sspeed_ovr);
  appendLog("feedrate:%lu\n",  out_report.feedrate);
  appendLog("sspeed:%lu\n",  out_report.sspeed);
  appendLog("step_mul:%u\n",  out_report.step_mul);
  appendLog("state:%u\n",  out_report.state);

  appendLog("\nwhb04_in_data\n");
  appendLog("btn_1:%u\n", in_report.btn_1);
  appendLog("btn_2:%u\n", in_report.btn_2);
  appendLog("wheel_mode:0x%.2X\n", in_report.wheel_mode);
  appendLog("wheel:%d\n", in_report.wheel);
  appendLog("xor_day:%u\n", in_report.xor_day);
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

char receivedChar;

void loop() {
  long newWheel = encWheel.read();
  deltaWheel = newWheel - oldWheelPos;
  oldWheelPos = newWheel;
  //if (deltaWheel)
  //  appendLog("deltaWheel:%d %d\n", deltaWheel, newWheel);
  
  long newEncLeft = encLeft.read();
  if (abs(newEncLeft - oldEncLeft) >= 4){
	deltaEncLeft = (newEncLeft - oldEncLeft) >> 2; //div 4
    oldEncLeft += deltaEncLeft << 2; //round(4)
  }else{
    deltaEncLeft = 0;
  }
  //if (deltaEncRight)
  //  appendLog("deltaEncLeft:%d %d\n", deltaEncLeft, newEncLeft);

  long newEncRight = encRight.read();
  if (abs(newEncRight - oldEncRight) >= 4){
	deltaEncRight = (newEncRight - oldEncRight) >> 2; //div 4
    oldEncRight += deltaEncRight << 2; //round(4)
  }else{
    deltaEncRight = 0;
  }
  //if (deltaEncRight)
  //  appendLog("deltaEncRight:%d %d\n", deltaEncRight, newEncRight);
    


  //For debugging purpose
  if (Serial.available() > 0) {
    receivedChar = Serial.read();
    
    if (receivedChar == '0'){
      print_values();
    }

    if( receivedChar == '1'){
      ESP.restart();
    }

    if (receivedChar == 'b'){
      if(report_btns.press(&fsmButton, BUTTON_STEP_UP))
        appendLog("Pressing Step up KBD_STEPSIZE_UP\n");
    }

    if (receivedChar == 'j'){
      if(report_btns.press(&fsmButton, BUTTON_STEP_DOWN))
        appendLog("Pressing Step up KBD_STEPSIZE_DWN\n");
    }

    if (receivedChar == '+'){
      appendLog("Simu EncLeft +4\n");
      deltaEncLeft = 4;
    }

    if (receivedChar == '-'){
      appendLog("Simu EncLeft -4\n");
      deltaEncLeft = -4;
    }

    if (receivedChar == '9'){
      appendLog("Simu EncLeft +8\n");
      deltaEncLeft = 8;
    }

    if (receivedChar == '*'){
      appendLog("Simu EncLeft -8\n");
      deltaEncLeft = -8;
    }
    
    if (receivedChar == '.'){
      appendLog("Simu deltaWheel 4\n");
      deltaWheel = 4;
    }
  }

  if(sendUsbPacket){
    xhc_send();
    sendUsbPacket = 0;
  }

  fsm_task();

}
