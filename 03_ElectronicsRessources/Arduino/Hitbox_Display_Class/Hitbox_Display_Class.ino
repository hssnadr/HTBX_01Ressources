#include <Arduino.h>
#include "global.h"
#include "NeopixelUtilities.h"
#include "SplitLineFollower.h"

// ShapeRectangle testRect(10, ledScreen.height/2., ledScreen.width/2., 0);
// ShapeRectangle testRect2(400, 400, ledScreen.width/2., ledScreen.height/2.);
SplitLineFollower *sceneSplitLine;

void setup()
{
  Serial.begin(38400);
  ledScreen.begin();

  sceneSplitLine = new SplitLineFollower();
  sceneSplitLine->begin();

  // sceneSplitLine = new SplitLineFollower();

  // testRect.setColor(RED);
  // testRect2.setColor(GREEN);
  // testRect.setAngle(PI/4.);
  // testRect.scaleTo(50.0, 0.5, 6000);
  // testRect.moveTo(100, 400, 10000);
}

void loop()
{
  ledScreen.clear();
  
  // RECTANGLE TEST
  // testRect.setAngle(cos(2*PI*millis()/1000));
  // testRect.update();
  // testRect2.update();

  sceneSplitLine->update();
  
  // Serial.print("testRect.getWidth \t");
  // Serial.println(testRect.getWidth());
  // Serial.print("testRect.getHeight \t");
  // Serial.println(testRect.getHeight());

  // sceneSplitLine.update();
  // sceneSplitLine.setImpact(10, 20); // test
  Serial.println("-----");    // test

  ledScreen.refresh();
  delay(5); // test
}
