#ifndef _HITBOX_DISPLAY_GLOBALS_H_
#define _HITBOX_DISPLAY_GLOBALS_H_

#include "NeopixelMatrix.h"

//--------------------------------
//---------- LED PANNEL ----------
//--------------------------------
// Leds configuration
#define COLS 60                 // total number of pixel columns
#define ROWS 30                 // total number of pixel rows
#define nStrip 5                // number of led strips ensembles (one ensemble per teensy pin, see library examples for pin connections)
#define nPix COLS *ROWS         // total number of leds
#define nPixStrip nPix / nStrip // number of pixel per strip

// // Pannel dimensions
#define dwX 16 // width between pixels in millimeters
#define dhY 35 // height between pixels in millimeters
// #define widthPannel COLS*dwX   // width of the led pannel in millimeters
// #define heightPannel ROWS*dhY  // height of the led pannel in millimeters

//--------------------------------
//--------- OCTOWS2811 -----------
//--------------------------------
// Define led strips to the led control library, to see pin connection check intro from File/Examples/OctoWS2811/BasicTest
DMAMEM int displayMemory[nPixStrip * 6];
int drawingMemory[nPixStrip * 6];
const int config = WS2811_GRB | WS2811_800kHz;
static OctoWS2811 leds(nPixStrip, displayMemory, drawingMemory, config); // led strip

static NeopixelMatrix ledScreen(&leds, ROWS, COLS, nStrip, dwX, dhY); // led screen

//--------------------------------
//------------ MIDI --------------
//--------------------------------
bool isNewTempo = false;
int tempoMS;
float tempoBPMUser;
float  tempoBPMSynch;

#endif
