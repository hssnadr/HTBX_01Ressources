/*
  Based on: https://github.com/ROUKIEN/DiamondSquare
*/

#ifndef _DIAMONDSQUARE_H_
#define _DIAMONDSQUARE_H_

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "ArrayUtilities.h"
#include <Arduino.h> // for serial debug

class DiamondSquare
{
  private:
    float ** dsMap;
    // float ** dsMapFloat;
    int mapSize;
    int range;
    
    void diamondStep(int, int);
    void squareStep(int, int);
    float dRand(float dMin, float dMax);
    void remapToFloats();

  public:
    DiamondSquare(float ** array_, int s);
    ~DiamondSquare();

    float ** processMap();
    void destroy();
};

#endif
