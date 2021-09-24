#include <Arduino.h>
#include "global.h"
#include "NeopixelUtilities.h"
#include "SplitLineFollower.h"
#include "DancingHorizontals.h"
#include "MovingRect.h"

SplitLineFollower *sceneSplitLine;
DancingHorizontals *sceneDancHoriz;
MovingRect *sceneMovingRect;
MovingRect *sceneMovingRect2;


void setup()
{
  Serial.begin(38400);
  ledScreen.begin();

  // sceneDancHoriz = new DancingHorizontals();

  sceneSplitLine = new SplitLineFollower();
  // sceneSplitLine->begin();

  // sceneMovingRect = new MovingRect(WHITE255);
  // sceneMovingRect2 = new MovingRect(RED);
}

void loop()
{
  ledScreen.clear();

  // ledScreen.hLine(5, 30, 50, GREEN);

  // sceneMovingRect->update();
  // sceneMovingRect2->update();

  // sceneDancHoriz->update();
  
  sceneSplitLine->update();
  // sceneSplitLine.setImpact(10, 20); // test

  // Serial.println("-----");    // test

  ledScreen.refresh();
}
