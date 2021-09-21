#include <Arduino.h>
#include "global.h"
#include "NeopixelUtilities.h"
#include "SplitLineFollower.h"
#include "DancingHorizontals.h"

SplitLineFollower *sceneSplitLine;
DancingHorizontals *sceneDancHoriz;

void setup()
{
  Serial.begin(38400);
  ledScreen.begin();

  sceneDancHoriz = new DancingHorizontals();

  // sceneSplitLine = new SplitLineFollower();
  // sceneSplitLine->begin();
}

void loop()
{
  ledScreen.clear();

  sceneDancHoriz->update();
  
  // sceneSplitLine->update();
  // sceneSplitLine.setImpact(10, 20); // test

  Serial.println("-----");    // test

  ledScreen.refresh();
}
