// #include "RGBClouds.h"
#include "DiamondSquare.h"
#include "MatrixTexture.h"

void drawRGBClouds() {
  MatrixTexture mt_(RED, ROWS, COLS);
  int n = 0;
  int sizeDS_ = 0;
  while (sizeDS_ < COLS)
  {
    n++;
    sizeDS_ = pow(2, n) + 1; // required for DS algorithm
  }
  sizeDS_ = pow(2, 3) + 1;
  float **map0_;
  map0_ = initFloats2(sizeDS_, sizeDS_);
  // Serial.println("waiting OK 2");
  DiamondSquare dsMap_(map0_, sizeDS_);
//  map0_ = dsMap_.processMap();
  
//  // texture_.setShadeMap(map_); // update texture shade map
//  mt_.setShadeMap(map0_); // update texture shade map
//
//  Serial.print("YK");
//  Serial.print("\t");
//  Serial.print("!!!");
//  Serial.println("");
//
  // Delete temp maps
  for (int i = 0; i < sizeDS_; i++)
  {
    delete map0_[i];
    // delete map_[i];
  }
  delete map0_;

//  Serial.print("still there?");
//  Serial.flush();

  // -------------------------------------------------
  
  // int colorClouds[3] = {RED, BLUE, MAGENTA};
  // RGBClouds rgbClouds = RGBClouds(colorClouds, 3, ROWS, COLS);
  // rgbClouds.update();
  // for(int i=0; i<COLS; i++) {
  //   for(int j=0; j<ROWS; j++) {
  //     int indx_ = getPixIndex(i,j);
  //     int color_ = rgbClouds.getColorPoint(i,j);
  //     setPixColor(indx_, color_);
  //   }
  // }
}

// ------------------------------------------------------------------
// #include <DiamondSquare.h>

// int n = 4;
// int sizeMap = pow(2, n) + 1;
// double ** map_;
// float minmap = RAND_MAX;
// float maxmap = -RAND_MAX;

// void setMapDiamondSquares() {
  // double ** map1;
  // map1 = genSquareMap(sizeMap);
  // DiamondSquare ds = DiamondSquare(map1, sizeMap);
  // map_ = ds.processMap();

  // Get range
  // minmap = RAND_MAX;
  // maxmap = -RAND_MAX;
  // for (int i = 0; i < sizeMap; i++) {
  //   for (int j = 0; j < sizeMap; j++) {
  //     if (minmap > map_[i][j]) {
  //       minmap = map_[i][j];
  //     }
  //     if (maxmap < map_[i][j]) {
  //       maxmap = map_[i][j];
  //     }
  //   }
  // }

  //  Serial.print(minmap);
  //  Serial.print('\t');
  //  Serial.print(maxmap);
  //  Serial.println();
// }

// void drawDiamondSquares(float bright_) {
  /*
     // bright_ = color intensity (float 0. ; 1.)
  */

//  for (int i = 0; i < COLS; i++) {
//    for (int j = 0; j < ROWS; j++) {
//      int imap_ = floor(i * sizeMap / ((float)COLS));
//      int jmap_ = floor(j * sizeMap / ((float)ROWS));
//      int col_ = (int)(120 * (map_[imap_][jmap_] - minmap) / (maxmap - minmap));
//
//      if(col_>60) {
//        col_ = 120-col_;
//      }
//      
//      col_ = 120 * pow(col_ / 120., 2);
//
//      col_ *= bright_;
//
//      int pix_ = getPixIndex(i, j);
//      setPixColor(pix_, (col_ << 16) | (0 << 8) | 0);
//    }
//  }
// }
