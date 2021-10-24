#include <Arduino.h>
#include "global.h"
// #include "NeopixelUtilities.h"
// #include "SplitLineFollower.h"
// #include "DancingHorizontals.h"
// #include "MovingRect.h"

// #include "_SHAPES/SimpleRectangle.h"
// #include "USER_ANIMATIONS/BarMovingUp.h""
#include "USER_SCENES/MyFirstScene.h"

// SplitLineFollower *sceneSplitLine;
// DancingHorizontals *sceneDancHoriz;
// MovingRect *sceneMovingRect;
// MovingRect *sceneMovingRect2;

bool isNote = false;
byte channel = 0;
byte note = 0;
byte velocity = 0;

MyFirstScene *scene1;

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

  //--------------------------------------------------------
  //                    SCENES SETUP
  //--------------------------------------------------------
  scene1 = new MyFirstScene();

  // ---------------------------
  // TEST HERITAGE
  // SimpleRectangle simpleRect(12, 15, 56, 45, RED);
  // // simpleRect.update();
  // Serial.println("----");
  // ---------------------------
  // TEST ANIMATION
  // BarMovingHorizontal *myAnim;
  // myAnim = new BarMovingHorizontal();
  // delete myAnim;
  // Serial.println("----");
  // ---------------------------
  // TEST SCENE + HERITAGE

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
  ledScreen.clear();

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

  //--------------------------------------------------------
  //                    MIDI UPDATE
  //--------------------------------------------------------
  // if(isNote) {
  //   scene1->setNote(channel, note, velocity);
  //   isNote = false;
  // }

  //--------------------------------------------------------
  //                    SCENES UPDATE
  //--------------------------------------------------------
  if (isNewTempo && tempoMS != 0)
  {
    if (tempoMS != scene1->getTempoMs())
    {
      scene1->setTempoMs(tempoMS);
      isNewTempo = false;
    }
  }
  scene1->update();

  if (tempoTrigger)
  {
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

void mainSetNote(byte channel_, byte note_, byte velocity_)
{
  // Call by Midi.ino script
  scene1->setNote(channel_, note_, velocity_);
}

void mainStopNote(byte channel_, byte note_)
{
  scene1->stopNote(channel_, note_);
}