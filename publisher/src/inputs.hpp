// string keys[2][2];
#include <iostream>
using namespace std;

#include <USB.h>
#include <USBHIDKeyboard.h>
#include <USBCDC.h>

uint16_t keys[3][4] = {
  {KEY_ESC,KEY_F1,KEY_F2,KEY_F3},
  { '`', '1', '2', '3' },
  { KEY_LEFT_SHIFT,'z','x','c' }
};