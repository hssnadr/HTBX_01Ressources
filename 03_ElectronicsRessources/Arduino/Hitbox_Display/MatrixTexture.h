#ifndef _MATRIXTEXTURE_H_
#define _MATRIXTEXTURE_H_

#include <Arduino.h>
#include "ArrayUtilities.h"
#include "NeopixelUtilities.h"

class MatrixTexture
{
  private:
    int color;
    int rows;
    int cols;
    float ** mapShade;
    int ** mapColor;
    bool isShine = false;
    double timeShine0;

    int getShadedColor(float shade_);

  public:
    MatrixTexture(int color_, int rows_, int cols_);
    ~MatrixTexture();
    void setShadeMap(float **mapShade_);
    void update();
    void trigShine();
    int getColorPoint(int indRow_, int indCol_);
};

#endif /* _MATRIXTEXTURE_H_ */
