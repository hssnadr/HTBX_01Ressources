#include <Arduino.h>
#include "global.h"
// #include "NeopixelUtilities.h"
// #include "SplitLineFollower.h"
// #include "DancingHorizontals.h"
// #include "MovingRect.h"

#include "_SHAPES/SimpleRectangle.h"
#include "USER_ANIMATIONS/BarMovingHorizontal.h"
#include "USER_SCENES/MyFirstScene.h"

// SplitLineFollower *sceneSplitLine;
// DancingHorizontals *sceneDancHoriz;
// MovingRect *sceneMovingRect;
// MovingRect *sceneMovingRect2;

float param1 = 0.0f;
float param2 = 0.0f;
bool tempoTrigger = false;

void setup()
{
  //--------------------------------------------------------
  //                MIDI AND SERIAL SETUP
  //--------------------------------------------------------
  Serial.begin(38400);
  usbMIDI.setHandleNoteOn(myNoteOn);
  usbMIDI.setHandleNoteOff(myNoteOff);
  usbMIDI.setHandleControlChange(myControlChange);
  usbMIDI.setHandleClock(myClock);
  usbMIDI.setHandleStart(myStart);
  usbMIDI.setHandleContinue(myContinue);
  usbMIDI.setHandleStop(myStop);
  
  //--------------------------------------------------------
  //                   LED SCREEN SETUP
  //--------------------------------------------------------
  ledScreen.begin();


  delay(200);
  // ---------------------------
  // TEST HERITAGE
    // delay(200);
    // // SimpleRectangle *simpleRect; // test heritage
    // // simpleRect = new SimpleRectangle(12, 15, 56, 45, RED);
    SimpleRectangle simpleRect(12, 15, 56, 45, RED);
    // simpleRect.update();
    Serial.println("----");
  // ---------------------------
  // TEST ANIMATION
  BarMovingHorizontal *myAnim;
  myAnim = new BarMovingHorizontal();
  delete myAnim;
  Serial.println("----");
  // ---------------------------
  // TEST SCENE + HERITAGE
  MyFirstScene *myScene;
  myScene = new MyFirstScene();
  delete myScene;
  Serial.println("----");
  // ---------------------------

  // sceneDancHoriz = new DancingHorizontals();

  // sceneSplitLine = new SplitLineFollower();
  // sceneSplitLine->begin();

  // sceneMovingRect = new MovingRect(WHITE255);
  // sceneMovingRect2 = new MovingRect(RED);

  setupSerial1(); // initialize Serial1
  Serial.println("End setup()");
}

void loop()
{
  // Midi
  usbMIDI.read();

  // Serial 1
  loopSerial1(); // Get message from Serial1

  // ------------------------
  // Serial.print(100 * param1);
  // Serial.print("\t");
  // Serial.print(100 * param2);
  // Serial.print("\t");
  // if(tempoTrigger) {
  //   Serial.print(5);
  //   tempoTrigger = false;
  // } else {
  //   Serial.print(0);
  // }
  // Serial.println();
  // ------------------------
  

  ledScreen.clear();

  if(tempoTrigger) {
    // sceneMovingRect->trigAction();
    Serial.println("TRIG");
    tempoTrigger = false;
  }

  // sceneMovingRect2->controlAction(param1);

  // sceneMovingRect->update();
  // sceneMovingRect2->update();

  

  // sceneDancHoriz->update();
  
  // sceneSplitLine->update();
  // sceneSplitLine.setImpact(10, 20); // test

  // Serial.println("-----");    // test

  ledScreen.refresh();
}
