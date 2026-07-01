#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/.arduino-cli/data/packages/esp8266/hardware/esp8266/3.1.2/variants/esp8285/initD9D10Pins.cpp"
#include "Arduino.h"

// The 8285 allows the use of GPIO pins 9 and 10, so set them to inputs
// on startup just like the other pins.  This allows their use for interrupts
// as well
void initVariant() {
  pinMode(9, INPUT);
  pinMode(10, INPUT);
}

