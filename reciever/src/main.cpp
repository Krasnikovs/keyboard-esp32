
#include <Arduino.h>


#include <esp_now.h>
#include <WiFi.h>
// #include <HIDTypes.h>
// #include <HIDKeyboardTypes.h>

// #include "USB.h"
// #include "USBHIDMouse.h"
// #include "USBHIDKeyboard.h"
#include <USB.h>
#include <USBHIDKeyboard.h>
#include <USBCDC.h>

USBHIDKeyboard Keyboard;
// USBCDC m_serial;
// ESPUSB *m_usb;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_msg_char {
  uint16_t msg_char_;
  int modifier;
} struct_msg_char;

typedef struct struct_message {
  int print_msg;
  struct_msg_char msg[2];
  // uint16_t msg_char_;
  int msg_count;
} struct_message;

// Create a struct_message called myData
struct_message myData;

// char recData;
uint16_t recData;
int newData;
int dataModifier;

int old_msg_count;
uint16_t old_msg_char[2];

bool release_old = true;
bool press_new = true;
// void out(char simbol);
// static void
// usbEventCallback(void*            arg,
//                  esp_event_base_t event_base,
//                  int32_t          event_id,
//                  void*            event_data) {
//   if (event_base == ARDUINO_USB_EVENTS) {
//     arduino_usb_event_data_t* data = (arduino_usb_event_data_t*)event_data;
//     switch (event_id) {
//       case ARDUINO_USB_STARTED_EVENT:
//         m_serial.println("USB PLUGGED");
//         break;
//       case ARDUINO_USB_STOPPED_EVENT:
//         m_serial.println("USB UNPLUGGED");
//         break;
//       case ARDUINO_USB_SUSPEND_EVENT:
//         m_serial.printf("USB SUSPENDED: remote_wakeup_en: %u\n",
//                         data->suspend.remote_wakeup_en);
//         break;
//       case ARDUINO_USB_RESUME_EVENT:
//         m_serial.println("USB RESUMED");
//         break;

//       default:
//         break;
//     }
//   } else if (event_base == ARDUINO_USB_HID_EVENTS) {
//     arduino_usb_hid_event_data_t* data =
//       (arduino_usb_hid_event_data_t*)event_data;
//     switch (event_id) {
//       case ARDUINO_USB_HID_SET_PROTOCOL_EVENT:
//         m_serial.printf("HID SET PROTOCOL: %s\n",
//                         data->set_protocol.protocol ? "REPORT" : "BOOT");
//         break;
//       case ARDUINO_USB_HID_SET_IDLE_EVENT:
//         m_serial.printf("HID SET IDLE: %u\n", data->set_idle.idle_rate);
//         break;

//       default:
//         break;
//     }
//   }
// }



// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  // Serial.print("Bytes received: ");
  // Serial.println(len);
  // Serial.println(myData.msg_char[0]);
  // Serial.println(myData.print_msg);

  // Keyboard.press(myData.a[0]);
  // recData = myData.msg_char[0];
  // recData = myData.msg_char_;
  newData = myData.print_msg;
  // dataModifier = myData.modifier;
  // Serial.println(myData.b);
  // Serial.println();
}

void setup() {

  // m_serial.onEvent(usbEventCallback);
  // Keyboard.onEvent(usbEventCallback);
  // USB.onEvent(usbEventCallback);

  // Serial.begin(115200);
  // m_serial.begin(115200);
  
  // while (!Serial) {
	// 	delay(10);
	// }
  // Serial.println("Starting...");
  // Serial.println("Initializing keyboard and usb...");
  USB.begin();
  // m_usb = &USB;
  // m_usb->begin();
  Keyboard.begin();
  delay(100);
  // Set device as a Wi-Fi Station

  // Serial.println("Initializing wifi...");
  WiFi.mode(WIFI_STA);
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    // Serial.println("Error initializing ESP-NOW");
    return;
  }

  delay(100);
  
  // // Once ESPNow is successfully Init, we will register for recv CB to
  // // get recv packer info
  // // esp_now_register_recv_cb(OnDataRecv);
  // esp_now_recv_cb_t(OnDataRecv);
  // esp_now_register_recv_cb(OnDataRecv);
  if(esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv)) == ESP_OK)
  {
    // Serial.println("receive calback registered OK");
  }
  // esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
  // Serial.println("Ready.");
}
 
void loop() {
  
  // if (newData == 1) {
  //   if (dataModifier == 2) {
  //     // recData = KEY_KP_ENTER;
  //     if (recData == 1) {
  //       Keyboard.press(KEY_KP_ENTER);
  //       delay(5);
  //       Keyboard.release(KEY_KP_ENTER);
  //     } else if (recData == 2) {
  //       Keyboard.press(KEY_KP_PLUS);
  //       delay(5);
  //       Keyboard.release(KEY_KP_PLUS);
  //     }
      
  //   } else if (dataModifier == 0) {
  //     Keyboard.press('0'+recData);
  //     delay(5);
  //     Keyboard.release('0'+recData);
  //   }
    
  // }
  // Serial.println(newData);

  if (true) {
    for (int i = 0; i < old_msg_count; i++) {
      release_old = true;
      for (int j = 0; j < myData.msg_count; j++) {
        if (myData.msg[j].msg_char_ == old_msg_char[i]) {
        // if (myData.msg_char_ == old_msg_char[i]) {
          release_old = false;
          break;
        }
      }
      if (release_old) {
        Keyboard.release(old_msg_char[i]);
      }
    }
    for (int i = 0; i < myData.msg_count; i++) {
      press_new = true;
      for (int j = 0; j < old_msg_count; j++) {
        if (myData.msg[i].msg_char_ == old_msg_char[j]) {
        // if (myData.msg_char_ == old_msg_char[i]) {
          press_new = false;
          break;
        }
      }
      if (press_new) {
        // Keyboard.press(myData.msg_char_);
        Keyboard.press(myData.msg[i].msg_char_);
      }
    }
  } 
  // else if (newData == 0) {
  //   Keyboard.releaseAll();
  // }
  
  old_msg_count = myData.msg_count;
  for (int i = 0; i < myData.msg_count; i++) {
    old_msg_char[i] = myData.msg[i].msg_char_;
    // old_msg_char[i] = myData.msg_char_;
  }

  newData = 0;
  delay(10);
}
