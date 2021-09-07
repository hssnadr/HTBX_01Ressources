/*
   https://github.com/ROUKIEN/DiamondSquare
*/

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <Arduino.h>

class DiamondSquare
{
  private:
    double random_range;
    double min_val;
    double max_val;

    double ** map;
    int size;

    int range;

  public:
    DiamondSquare(double ** array, int s);
    ~DiamondSquare();

    double ** process();
    void _on_start();
    void _on_end();
    void diamondStep(int, int);
    void squareStep(int, int);

    double dRand(double dMin, double dMax);
};

// ------------------------------------------------------------------------

double ** gen_table(int factor)
{
  int size = factor;

  double ** map = new double *[size];
  for (int i = 0; i < size; i++)
  {
    map[i] = new double[size];
    for (int j = 0; j < size; j++)
      map[i][j] = 0.0;
  }
  return map;
}

void drawDiamondSquares() {
  // double range = 5; // +-10
  int n = 4;
  int size = pow(2, n) + 1;

  // std::cout << "size : " << size << std::endl;

  double ** map1 = gen_table(size);

  DiamondSquare ds(map1, size);
  double ** map_ = ds.process();

  // Get range
  float minmap = RAND_MAX;
  float maxmap = -RAND_MAX;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (minmap > map_[i][j]) {
        minmap = map_[i][j];
      }
      if (maxmap < map_[i][j]) {
        maxmap = map_[i][j];
      }
    }
  }

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      int col_ = (int)(120*(map_[i][j]-minmap)/(maxmap-minmap));
      col_ = 120 * pow(col_/120., 2);

//      float speed_ = cos(millis() / 5000.);
//      col_ = col_*(0.5*abs(speed_)+0.5);

//      int imap_ = map(i, 0, size, 0, COLS);
//      int jmap_ = map(i, 0, size, 0, ROWS);
      int pix_ = getPixIndex(ROWS - i, j);
      setPixColor(pix_, (col_ << 16) | (0 << 8) | 0);
      
      
//      Serial.print(imap_);
//      Serial.print('\t');
//      Serial.print(jmap_);
//      Serial.println();
    }
  }
}

// ------------------------------------------------------------------------

DiamondSquare::DiamondSquare(double ** array, int s)
{
  map = array;
  size = s;
  range = 5;
}

DiamondSquare::~DiamondSquare()
{
  //@TODO delete map
  for (int i = 0; i < size; i++)
  {
    delete map[i];
  }
  delete map;
}

double ** DiamondSquare::process()
{
  _on_start();

  //Processing...
  for (int sideLength = size - 1; sideLength >= 2; sideLength /= 2, range /= 2)
  {
    int halfSide = sideLength / 2;

    squareStep(sideLength, halfSide);
    diamondStep(sideLength, halfSide);
  }
  _on_end();

  return map;
}

/**
   Performs the diamond step on the map.
*/
void DiamondSquare::diamondStep(int sideLength, int halfSide)
{
  for (int x = 0; x < size - 1; x += halfSide)
  {
    for (int y = (x + halfSide) % sideLength; y < size - 1; y += sideLength)
    {
      double avg = map[(x - halfSide + size - 1) % (size - 1)][y] +
                   map[(x + halfSide) % (size - 1)][y] +
                   map[x][(y + halfSide) % (size - 1)] +
                   map[x][(y - halfSide + size - 1) % (size - 1)];
      avg /= 4.0 + dRand(-range, range);
      map[x][y] = avg;

      if (x == 0) map[size - 1][y] = avg;
      if (y == 0) map[x][size - 1] = avg;
    }
  }
}

/**
   Performs the square step on the map.
*/
void DiamondSquare::squareStep(int sideLength, int halfSide)
{
  for (int x = 0; x < size - 1; x += sideLength)
  {
    for (int y = 0; y < size - 1; y += sideLength)
    {
      double avg = map[x][y] + map[x + sideLength][y] + map[x][y + sideLength] + map[x + sideLength][y + sideLength];
      avg /= 4.0;
      map[x + halfSide][y + halfSide] = avg + dRand(-range, range);
    }
  }
}

void DiamondSquare::_on_start()
{
  // Defining the corners values :
  map[0][0] = map[0][size - 1] = map[size - 1][0] = map[size - 1][size - 1] = 100;
  // Initializing srand for random values :
  //srand(time(NULL));
}

void DiamondSquare::_on_end()
{

}

double DiamondSquare::dRand(double dMin, double dMax)
{
  double d = (double)rand() / RAND_MAX;
  return dMin + d * (dMax - dMin);
}
