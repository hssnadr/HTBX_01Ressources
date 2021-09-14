#include "RGBClouds.h"

RGBClouds::RGBClouds(int *colors_, int nTexture_, int rows_, int cols_)
{
  this->nTexture = nTexture_;
  this->rows = rows_;
  this->cols = cols_;

  for (int i = 0; i < this->nTexture; i++)
  {
    Serial.print("texture");
    Serial.print("\t");
    Serial.print(i);
    Serial.print("\t");
    Serial.print(this->nTexture);
    Serial.println("");
    this->textures.push_back(new MatrixTexture(colors_[i], this->rows, this->cols));
    // this->initCloudMap(*this->textures[i]);
    Serial.println("still there?");
  }
}

RGBClouds::~RGBClouds()
{
  // delete textures
}

void RGBClouds::update()
{
  // Update textures
  for (int i = 0; i < this->nTexture; i++)
  {
    this->textures[i]->update();
  }
}

int RGBClouds::getColorPoint(int indRow_, int indCol_)
{
  int color_ = this->textures[0]->getColorPoint(indRow_, indCol_);
  for (int k = 1; k < this->nTexture; k++)
  {
    color_ = colorMultiply(color_, this->textures[k]->getColorPoint(indRow_, indCol_)); // //!!\\ CHECK COL & ROW index
  }
  return color_;
}

void RGBClouds::initCloudMap(MatrixTexture &texture_)
{
  // Get minimum range
  int minRange_ = this->rows;
  if (this->cols > minRange_)
  {
    minRange_ = this->cols;
  }

  // Init diamond square map size
  int n = 0;
  int sizeDS_ = 0;
  while (sizeDS_ < minRange_)
  {
    n++;
    sizeDS_ = pow(2, n) + 1; // required for DS algorithm
  }
  float **map0_;
  map0_ = initFloats2(sizeDS_, sizeDS_);
  Serial.println("waiting OK 2");
  DiamondSquare dsMap_(map0_, sizeDS_);

  // printRamUsage(); // RAM MONITOR

  // Delete temp maps
//  for (int i = 0; i < sizeDS_; i++)
//  {
//    delete map0_[i];
//  }
//  delete map0_;

  // float **map_;
  // map_ = dsMap_.processMap();
  map0_ = dsMap_.processMap();
  
  // texture_.setShadeMap(map_); // update texture shade map
  texture_.setShadeMap(map0_); // update texture shade map

  Serial.print("LK");
  Serial.print("\t");
  Serial.print("!!!");
  Serial.println("");

  // Delete temp maps
//  for (int i = 0; i < sizeDS_; i++)
//  {
//    delete map0_[i];
//    // delete map_[i];
//  }
//  delete map0_;
//  // delete map_;
}
