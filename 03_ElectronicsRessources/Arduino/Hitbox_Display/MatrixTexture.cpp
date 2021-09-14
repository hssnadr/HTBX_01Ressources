#include "MatrixTexture.h"

MatrixTexture::MatrixTexture(int color_, int rows_, int cols_)
{
  this->color = color_;
  this->rows = rows_;
  this->cols = cols_;

  this->mapShade = initFloats2(this->rows, this->cols);
  this->mapColor = initInts2(this->rows, this->cols);
}

MatrixTexture::~MatrixTexture()
{
  for (int i = 0; i < this->rows; i++)
  {
    delete this->mapShade[i];
    delete this->mapColor[i];
  }
  delete this->mapShade;
  delete this->mapColor;
}

void MatrixTexture::setShadeMap(float **mapShade_)
{
  for (int i = 0; i < this->cols; i++)
  {
    for (int j = 0; j < this->rows; j++)
    {
      Serial.print(i);
      Serial.print("\t");
      Serial.print(j);
      Serial.println("");
      // this->mapShade[i][j] = 5; // OK
      // this->mapColor[i][j] = 453; // OK
      // Serial.println(this->mapColor[i][j]); // OK
      
      Serial.println(mapShade_[i][j]);
      
//      this->mapShade[i][j] = mapShade_[i][j];                            // update shade map
//      this->mapColor[i][j] = this->getShadedColor(this->mapShade[i][j]); // update color map
    }
  }
  Serial.println("Here ok?");
}

int MatrixTexture::getShadedColor(float shade_)
{
  int red_ = getRed(this->color);
  int green_ = getGreen(this->color);
  int blue_ = getBlue(this->color);

  // Red factor
  red_ *= shade_;
  if (red_ > 255)
    red_ = 255;

  // Green ...
  green_ *= shade_;
  if (green_ > 255)
    green_ = 255;

  // ...
  blue_ *= shade_;
  if (blue_ > 255)
    blue_ = 255;

  return (red_ << 16) | (green_ << 8) | blue_;
}

void MatrixTexture::trigShine()
{
  this->isShine = true;
  this->timeShine0 = millis();
}

void MatrixTexture::update()
{
  if (this->isShine)
  {
    float intens_ = 0.1; // add 10% color intensity
    float ellaps_ = PI * (millis() - this->timeShine0) / 300.;
    for (int i = 0; i < this->cols; i++)
    {
      for (int j = 0; j < this->rows; j++)
      {
        if (this->mapShade[i][j] > 0.0)
          this->mapColor[i][j] = this->getShadedColor(this->mapShade[i][j] + intens_ * cos(ellaps_));
      }
    }

    if (ellaps_ >= PI / 2.)
    {
      this->isShine = false;
    }
  }
}

int MatrixTexture::getColorPoint(int indRow_, int indCol_)
{
  return this->mapColor[indRow_][indCol_];
}
