/*
  Based on: https://github.com/ROUKIEN/DiamondSquare
*/

#include "DiamondSquare.h"

DiamondSquare::DiamondSquare(double **array_, int s)
{
  this->dsMap = array_;
  this->mapSize = s;
  this->range = 5;
}

DiamondSquare::~DiamondSquare()
{
  //@TODO delete map
  for (int i = 0; i < this->mapSize; i++)
  {
    delete this->dsMap[i];
    delete this->dsMapFloat[i];
  }
  delete this->dsMap;
  delete this->dsMapFloat;
}

float **DiamondSquare::processMap()
{
  // Init map corners
  this->dsMap[0][0] = this->dsMap[0][this->mapSize - 1] = this->dsMap[this->mapSize - 1][0] = this->dsMap[this->mapSize - 1][this->mapSize - 1] = 100;

  // Processing...
  for (int sideLength = this->mapSize - 1; sideLength >= 2; sideLength /= 2, this->range /= 2)
  {
    int halfSide = sideLength / 2;

    squareStep(sideLength, halfSide);
    diamondStep(sideLength, halfSide);
  }
  this->remapToFloats();

  return this->dsMapFloat;
}

/**
   Performs the diamond step on the map.
*/
void DiamondSquare::diamondStep(int sideLength, int halfSide)
{
  for (int x = 0; x < this->mapSize - 1; x += halfSide)
  {
    for (int y = (x + halfSide) % sideLength; y < this->mapSize - 1; y += sideLength)
    {
      double avg = this->dsMap[(x - halfSide + this->mapSize - 1) % (this->mapSize - 1)][y] +
                   this->dsMap[(x + halfSide) % (this->mapSize - 1)][y] +
                   this->dsMap[x][(y + halfSide) % (this->mapSize - 1)] +
                   this->dsMap[x][(y - halfSide + this->mapSize - 1) % (this->mapSize - 1)];
      avg /= 4.0 + this->dRand(-this->range, this->range);
      this->dsMap[x][y] = avg;

      if (x == 0)
        this->dsMap[this->mapSize - 1][y] = avg;
      if (y == 0)
        this->dsMap[x][this->mapSize - 1] = avg;
    }
  }
}

/**
   Performs the square step on the map.
*/
void DiamondSquare::squareStep(int sideLength, int halfSide)
{
  for (int x = 0; x < this->mapSize - 1; x += sideLength)
  {
    for (int y = 0; y < this->mapSize - 1; y += sideLength)
    {
      double avg = this->dsMap[x][y] + this->dsMap[x + sideLength][y] + this->dsMap[x][y + sideLength] + this->dsMap[x + sideLength][y + sideLength];
      avg /= 4.0;
      this->dsMap[x + halfSide][y + halfSide] = avg + this->dRand(-this->range, this->range);
    }
  }
}

void DiamondSquare::remapToFloats()
{
  // Set all values between 0.0 and 1.0
  this->dsMapFloat = initFloats2(this->mapSize, this->mapSize);

  double min_ = getDoubles2Min(this->dsMap, this->mapSize, this->mapSize);
  double max_ = getDoubles2Max(this->dsMap, this->mapSize, this->mapSize);
  for (int i = 0; i < this->mapSize; i++)
  {
    for (int j = 0; j < this->mapSize; j++)
    {
      this->dsMapFloat[i][j] = (float)((this->dsMap[i][j] - min_) / (max_ - min_));
    }
  }
}

double DiamondSquare::dRand(double dMin, double dMax)
{
  double d = (double)rand() / RAND_MAX;
  return dMin + d * (dMax - dMin);
}
