class MatrixTexture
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
    MatrixTexture(double ** map_, int sizeMap_, int color_);
    ~MatrixTexture();

    double ** processMap();
    void _on_start();
    void _on_end();
    void diamondStep(int, int);
    void squareStep(int, int);

    double dRand(double dMin, double dMax);
};