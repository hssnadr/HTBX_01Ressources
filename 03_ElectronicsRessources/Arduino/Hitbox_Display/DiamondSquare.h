/*
  Based on: https://github.com/ROUKIEN/DiamondSquare
*/

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "ArrayUtilities.h"

class DiamondSquare
{
  private:
    double ** dsMap;
    float ** dsMapFloat;
    int mapSize;
    int range;
    
    void diamondStep(int, int);
    void squareStep(int, int);
    double dRand(double dMin, double dMax);
    void remapToFloats();

  public:
    DiamondSquare(double ** array_, int s);
    ~DiamondSquare();

    float ** processMap();
};
