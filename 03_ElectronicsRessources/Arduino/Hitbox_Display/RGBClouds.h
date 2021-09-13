#ifndef _RGBCLOUDS_H_
#define _RGBCLOUDS_H_

#include "DiamondSquare.h"
#include "MatrixTexture.h"
#include "ArrayUtilities.h"
#include <vector>
#include <math.h>

class RGBClouds
{
  private:
    std::vector<MatrixTexture *> textures;
    int nTexture;
    int rows;
    int cols;

    void initCloudMap(MatrixTexture& texture_);

  public:
    RGBClouds(int *colors_, int nTexture_, int rows_, int cols_);
    ~RGBClouds();
    void update();
    int getColorPoint(int indRow_, int indCol_);
};

#endif /* _RGBCLOUDS_H_ */
