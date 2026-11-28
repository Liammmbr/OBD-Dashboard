#include "obd2.h"
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("OBD-II Dashboard");
  Serial.println("System initialized");
}

void loop() {
  // Vehicle data acquisition will go here.

  // Dashboard updates will go here.

  delay(10);
}