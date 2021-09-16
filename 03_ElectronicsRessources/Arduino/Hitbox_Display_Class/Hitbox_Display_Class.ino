#include <Arduino.h>
#include "global.h"
#include "NeopixelUtilities.h"
#include "SplitLineFollower.h"


#include "ShapeRectangle.h"
ShapeRectangle rectTest(30, 40, ledScreen.width/2., ledScreen.height/2.);

SplitLineFollower sceneSplitLine();

void setup() {
  Serial.begin(38400);
  ledScreen.begin();

  rectTest.setColor(GREEN); // test
  rectTest.scaleTo(2.0, 0.5, 1000); // test
}

void loop() {
   rectTest.update(); // test
   ledScreen.refresh();
   Serial.println("still there"); // test
}
