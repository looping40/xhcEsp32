#include "USB.h"
#include "USBHID_HXC04.h"
#include "screens.h"
#include "globals.h"
#include "pendant.h"
#include "log.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include "driver/adc.h"

USBHIDXHC04ESP32 HidVendor(sizeof(whb0x_in_data));

hw_timer_t *timer = NULL;

void ARDUINO_ISR_ATTR setCommKO() {
  setCommState(false);
}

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
        pendant.recev((arduino_usb_hid_vendor_event_data_t*)event_data);
        timerWrite(timer, 0); //reset timer (feed watchdog)
        setCommState(true);
        break;

      case ARDUINO_USB_HID_VENDOR_OUTPUT_EVENT:
        appendLog("HID VENDOR OUTPUT: len:%u\n", data->len);
        for(uint16_t i=0; i<data->len; i++){
          appendLog(" %.2X", HidVendor.read());
        }
        appendLog("\n");
        break;
      
      default:
        break;
    }
  }
}


void setup() {
  Serial.begin(230400);
  
  HidVendor.onEvent(vendorEventCallback);
  HidVendor.begin();

  USB.usbVersion(0x0110);
  USB.usbClass(0);
  USB.usbSubClass(0);
  USB.VID(0x10CE);
  USB.PID(0xEB70);
  USB.usbProtocol(0);
  USB.firmwareVersion(0);
  USB.manufacturerName("Nicolas");
  USB.productName("Xhc04");
  USB.serialNumber("12345");
  USB.begin();

  timer = timerBegin(1, 80, true);                  //timer 1, div 80
  timerAttachInterrupt(timer, &setCommKO, true);    //attach callback
  timerAlarmWrite(timer, 500000, true);             //set time in us
  timerAlarmEnable(timer);                          //enable interrupt
  
  //adc_power_off();        //adc_power_release();
  WiFi.disconnect(true);  // Disconnect from the network
  WiFi.mode(WIFI_OFF);    // Switch WiFi off
}

char receivedChar;

void loop() {
  long newEncLeft = encLeft.read();
  if (abs(newEncLeft - oldEncLeft) >= 4){
	  deltaEncLeft = (newEncLeft - oldEncLeft) >> 2; //div 4
    oldEncLeft += deltaEncLeft << 2; //round(4)
  }else{
    deltaEncLeft = 0;
  }
  //if (deltaEncLeft)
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
    
    if (receivedChar == 'p'){
      pendant.print_values();
    }

    if( receivedChar == 'r'){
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
      appendLog("Simu EncRight +1\n");
      deltaEncRight = 1;
    }

    if (receivedChar == '-'){
      appendLog("Simu EncRight -1\n");
      deltaEncRight = -1;
    }

    if (receivedChar == '9'){
      appendLog("Simu EncLeft +1\n");
      deltaEncLeft = 1;
    }

    if (receivedChar == '*'){
      appendLog("Simu EncLeft -1\n");
      deltaEncLeft = -1;
    }
    
    if (receivedChar == '.'){
      appendLog("Simu WheelSpeed 4\n");
      pendant.setReport_wheelSpeed(6);
    }
  }

  pendant.send();
  
  fsm_task();

}
