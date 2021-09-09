/*
   https://github.com/ROUKIEN/DiamondSquare
*/

class DiamondSquare
{
  private:
    double random_range;
    double min_val;
    double max_val;

    double ** dsMap;
    int mapSize;

    int range;

    void resetMap();

  public:
    DiamondSquare(double ** array_, int s);
    ~DiamondSquare();

    double ** processMap();
    void _on_start();
    void _on_end();
    void diamondStep(int, int);
    void squareStep(int, int);

    double dRand(double dMin, double dMax);
};

// ------------------------------------------------------------------------

double ** gen_table(int factor)
{
  int size_ = factor;

  double ** map_ = new double *[size_];
  for (int i = 0; i < size_; i++)
  {
    map_[i] = new double[size_];
    for (int j = 0; j < size_; j++)
      map_[i][j] = 0.0;
  }
  return map_;
}

int n = 4;
int sizeMap = pow(2, n) + 1;
double ** map_;
float minmap = RAND_MAX;
float maxmap = -RAND_MAX;

void setMapDiamondSquares() {
  double ** map1;
  map1 = gen_table(sizeMap);
  DiamondSquare ds = DiamondSquare(map1, sizeMap);
  map_ = ds.processMap();

  // Get range
  minmap = RAND_MAX;
  maxmap = -RAND_MAX;
  for (int i = 0; i < sizeMap; i++) {
    for (int j = 0; j < sizeMap; j++) {
      if (minmap > map_[i][j]) {
        minmap = map_[i][j];
      }
      if (maxmap < map_[i][j]) {
        maxmap = map_[i][j];
      }
    }
  }

  //  Serial.print(minmap);
  //  Serial.print('\t');
  //  Serial.print(maxmap);
  //  Serial.println();
}

void drawDiamondSquares(float bright_) {
  /*
     bright_ = color intensity (float 0. ; 1.)
  */

  for (int i = 0; i < COLS; i++) {
    for (int j = 0; j < ROWS; j++) {
      int imap_ = floor(i * sizeMap / ((float)COLS));
      int jmap_ = floor(j * sizeMap / ((float)ROWS));
      int col_ = (int)(120 * (map_[imap_][jmap_] - minmap) / (maxmap - minmap));

      if(col_>60) {
        col_ = 120-col_;
      }
      
      col_ = 120 * pow(col_ / 120., 2);

      col_ *= bright_;

      int pix_ = getPixIndex(i, j);
      setPixColor(pix_, (col_ << 16) | (0 << 8) | 0);
    }
  }
}

// ------------------------------------------------------------------------

DiamondSquare::DiamondSquare(double ** array_, int s)
{
  this->dsMap = array_;
  this->mapSize = s;
  this->range = 6;
}

DiamondSquare::~DiamondSquare()
{
  //@TODO delete map
  for (int i = 0; i < this->mapSize; i++)
  {
    delete this->dsMap[i];
  }
  delete this->dsMap;
}

void DiamondSquare::resetMap()
{
  for (int i = 0; i < this->mapSize; i++)
  {
    for (int j = 0; j < this->mapSize; j++)
    {
      this->dsMap[i][j] = 0.0;
    }
  }
}

double ** DiamondSquare::processMap()
{
  // _on_start();
  this->resetMap();
  this->dsMap[0][0] = this->dsMap[0][this->mapSize - 1] = this->dsMap[this->mapSize - 1][0] = this->dsMap[this->mapSize - 1][this->mapSize - 1] = 100;

  //Processing...
  for (int sideLength = this->mapSize - 1; sideLength >= 2; sideLength /= 2, this->range /= 2)
  {
    int halfSide = sideLength / 2;

    squareStep(sideLength, halfSide);
    diamondStep(sideLength, halfSide);
  }
  this->_on_end();

  return this->dsMap;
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

      if (x == 0) this->dsMap[this->mapSize - 1][y] = avg;
      if (y == 0) this->dsMap[x][this->mapSize - 1] = avg;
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

void DiamondSquare::_on_start()
{
  // Defining the corners values :
  // map[0][0] = map[0][size - 1] = map[size - 1][0] = map[size - 1][size - 1] = 100;
  // Initializing srand for random values :
  //srand(time(NULL));
  //srand(millis());
}

void DiamondSquare::_on_end()
{

}

double DiamondSquare::dRand(double dMin, double dMax)
{
  double d = (double)rand() / RAND_MAX;
  // float d = random(100) / 100.;
  // Serial.println(dMin + d * (dMax - dMin));
  return dMin + d * (dMax - dMin);
}
