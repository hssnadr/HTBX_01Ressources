#include "RGBClouds.h"

void drawRGBClouds() {
  int colorClouds[3] = {RED, BLUE, MAGENTA};
  RGBClouds rgbClouds = RGBClouds(colorClouds, 3, ROWS, COLS);
  rgbClouds.update();
  for(int i=0; i<COLS; i++) {
    for(int j=0; j<ROWS; j++) {
      int indx_ = getPixIndex(i,j);
      int color_ = rgbClouds.getColorPoint(i,j);
      setPixColor(indx_, color_);
    }
  }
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
