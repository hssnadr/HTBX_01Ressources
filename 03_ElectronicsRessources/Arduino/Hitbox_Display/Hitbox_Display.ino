/*
   ref gaussian: https://www.alanzucconi.com/2015/09/09/understanding-the-gaussian-distribution/
   lib gaussian: https://github.com/ivanseidel/Gaussian/blob/master/examples/GaussianRandomPlot/GaussianRandomPlot.ino
*/
#include <Arduino.h>
#include <elapsedMillis.h>
#include <OctoWS2811.h> // reference: http://www.pjrc.com/teensy/td_libs_OctoWS2811.html

//--------------------------------
//----- RAM MONITOR + DEBUG ------
//--------------------------------
#include <cstdint>
#include "RamMonitor.h"
RamMonitor ram;
uint32_t   reporttime;

boolean isDebug = false;

//--------------------------------
//---------- LED PANNEL ----------
//--------------------------------
// Leds configuration
#define COLS 60                // total number of pixel columns
#define ROWS 30                // total number of pixel rows
#define nStrip 5               // number of led strips ensembles (one ensemble per teensy pin, see library examples for pin connections)
#define nPix COLS*ROWS         // total number of leds
#define nPixStrip nPix/nStrip  // number of pixel per strip

// Pannel dimensions
#define dwX 16                 // width between pixels in millimeters
#define dhY 35                 // height between pixels in millimeters
#define widthPannel COLS*dwX   // width of the led pannel in millimeters
#define heightPannel ROWS*dhY  // height of the led pannel in millimeters

// Screen refresh rate
elapsedMillis timerScrRefresh;
int dlyScrRefresh = 15;         // time in millisecond to refresh led pannel

//--------------------------------
//--------- OCTOWS2811 -----------
//--------------------------------
// Define led strips to the led control library, to see pin connection check intro from File/Examples/OctoWS2811/BasicTest
DMAMEM int displayMemory[nPixStrip * 6];
int drawingMemory[nPixStrip * 6];
const int config = WS2811_GRB | WS2811_800kHz;
OctoWS2811 leds(nPixStrip, displayMemory, drawingMemory, config);

//--------------------------------
//--------- UTILITIES ------------
//--------------------------------
// Led display variables
boolean isConnected = false;    // (unused?) if false led pannel is not refreshed (avoid serial connection issues)

// Serial buffer
char buff[20];                  // buffer to store incoming messages
int bufIndex = 0;               // index of the last received character

//--------------------------------
//------ COLOR N ANIMATION -------
//--------------------------------
// Led colors
#define BRIGHTNESS 255
#define BLACK0   ((0 << 16) | (0 << 8) | 0)        // ((RED << 16) | (GREEN << 8) | BLUE)
#define WHITE255   ((255 << 16) | (255 << 8) | 255)
#define RED   ((255 << 16) | (5 << 8) | 5)
#define GREEN   ((0 << 16) | (250 << 8) | 30)
#define YELLOW ((200 << 16) | (175 << 8) | 0)
#define BLUE ((0 << 16) | (0 << 8) | 255)
#define MAGENTA ((220 << 16) | (0 << 8) | 220)
int myColor = GREEN;

// Save screen animation mode
long timerSaveScreen0;         // time reference to launch save screen
int delSavModeActiv = 1000;   // delay in millis before to launch save screen

// Grid animation mode
boolean isGrid = false ;

// Hit animation
int timeHitDisplay = 100;      // duration of the hit animation
long timerHit0;
boolean isHit = false;

// End game animation
int timeEndGame = 1200;        // duration of the animation in millisecond
long timerEndGame0;
boolean switchToSaveMode = false ; // if true, switch to save screen after end game animation

//--------------------
// TEST
long timerClouds0;
//--------------------

void setup() {
  // Initialize ram monotoring
//  ram.initialize();
//  while (!Serial);
//  reporttime = millis();

  // Initialize serial communication
  Serial.begin(38400);
  if (Serial.available() > 0) {
    Serial.clear();
    delay(50);
  }
  timerSaveScreen0 = millis();

  setupSerial1(); // initialize Serial1

  // Initialize led strips
  leds.begin();
  leds.show();

  timerClouds0 = millis();
}

void loop() {
  //--------------------------------
  //---------- RAM MONITOR ---------
  //--------------------------------
//  uint32_t time = millis();
//  if ((time - reporttime) > 2000) {
//    reporttime = time;
//    report_ram();
//  };
//  ram.run();

  //--------------------------------
  //----- GET SERIAL MESSAGES ------
  //--------------------------------
  loopSerial1(); // Get message from Serial1
  // Get serial messages
  if (Serial.available() > 0) {
    // RECEIVE SERIAL MESSAGE
    bufIndex = 0;
    do
    {
      buff[bufIndex] = (char)Serial.read(); // Collect incoming serial character into char array
      if (buff[bufIndex] != -1) {
        bufIndex++;
      }
    } while (buff[bufIndex - 1] != '_');    // Each message ends with '_' character

    // USE SERIAL MESSAGE
    if (bufIndex == 10) {
      setPixelRGBColorFromSerial(buff);     // Get RGB color for a specific pixel
    }
    else {
      switch (buff[0]) {
        case 'I' :
          Serial.println("here I");
          setImpact(buff);
          break;
        default :
          Serial.println("default");
          getSerialCommand(buff); // Get other messages for extra command
          break;
      }
    }
  }

  if (isDebug) {
    isDebug = false;
    drawRGBClouds();
  }

  //--------------------------------
  //--------- ANIMATIONS -----------
  //--------------------------------
  // COLOR ANIMATION
  //float speed_ = millis() / 2000;
  //myColor = getColorReference(cos(speed_) * 255, sin(speed_) * 255, (1 - cos(speed_)) * 255);

  //  int speed_ = millis() / 250;
  //  int curColIndex_ = speed_ % 4;
  //  switch (curColIndex_) {
  //    case 0:
  //      myColor = BLUE;
  //      break;
  //    case 1:
  //      myColor = GREEN;
  //      break;
  //    case 2:
  //      myColor = RED;
  //      break;
  //    case 3:
  //      myColor = YELLOW;
  //      break;
  //    default:
  //      myColor = GREEN;
  //      break;
  //  }


  // SAVE SCREEN ANIMATION
  //  if (millis() - timerSaveScreen0 > delSavModeActiv) {
  //    isGrid = false ; // turn off grid
  //    // saveScreenAnimation(myColor);
  //  }

  // -------------------------------------------
  //  // TEST CLOUDS
  //  int ellaps_ = millis() - timerClouds0;
  //  if (ellaps_ > 2000) {
  //    // setMapDiamondSquares();
  //    timerClouds0 = millis();
  //  }
  //  float speed2_ = abs(sin(PI * ellaps_ / 2000.));
  //  // drawDiamondSquares(speed2_);

  // -------------------------------------------

  // GRID ANIMATION
  //  if (isGrid) {
  //    grid(myColor);
  //  }

  // END GAME ANIMATION
  //  if (millis() - timerEndGame0 < timeEndGame) {
  //    endGameAnimation(myColor);
  //  }
  //  else {
  //    // Switch to save mode after end game
  //    if (switchToSaveMode) {
  //      background(black);
  //      switchToSaveMode = false ;
  //    }
  //  }

  // HIT DISPLAY
  // hitDisplay(magenta);

  //--------------------------------
  //----------- DISPLAY ------------
  //--------------------------------
  // Display new led pattern
  if (timerScrRefresh >= dlyScrRefresh) {
    leds.show();
    timerScrRefresh = 0;
  }
}
