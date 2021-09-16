#ifndef _HITBOX_DISPLAY_GLOBALS_H_
#define _HITBOX_DISPLAY_GLOBALS_H_

#include "NeopixelMatrix.h"

//--------------------------------
//---------- LED PANNEL ----------
//--------------------------------
// Leds configuration
#define COLS 60                // total number of pixel columns
#define ROWS 30                // total number of pixel rows
#define nStrip 5               // number of led strips ensembles (one ensemble per teensy pin, see library examples for pin connections)
#define nPix COLS*ROWS         // total number of leds
#define nPixStrip nPix/nStrip  // number of pixel per strip

// // Pannel dimensions
#define dwX 16                 // width between pixels in millimeters
#define dhY 35                 // height between pixels in millimeters
#define widthPannel COLS*dwX   // width of the led pannel in millimeters
#define heightPannel ROWS*dhY  // height of the led pannel in millimeters

//--------------------------------
//--------- OCTOWS2811 -----------
//--------------------------------
// Define led strips to the led control library, to see pin connection check intro from File/Examples/OctoWS2811/BasicTest
DMAMEM int displayMemory[nPixStrip * 6];
int drawingMemory[nPixStrip * 6];
const int config = WS2811_GRB | WS2811_800kHz;
OctoWS2811 leds(nPixStrip, displayMemory, drawingMemory, config);

static NeopixelMatrix screenLeds(&leds, ROWS, COLS, nStrip, dwX, dhY);
// static NeopixelMatrix screenLeds(&leds, 30, 60, 5, 12, 23);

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

#endif
