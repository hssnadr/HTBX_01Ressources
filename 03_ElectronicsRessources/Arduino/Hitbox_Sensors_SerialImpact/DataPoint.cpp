#include "DataPoint.h"
#include <math.h>
#include <Arduino.h>

DataPoint::DataPoint() {
  for (int i = 0; i < NMEAN; i++) {
    this->dataCollect[i] = 0;
  }
}

DataPoint::~DataPoint() {

}

void DataPoint::pushVal(int val_) {
  this->dataCollect[this->curIndex] = val_;

  // update curent index
  this->curIndex++;
  if (this->curIndex >= NMEAN) {
    this->curIndex = 0;
  }
}

float DataPoint::getVal() {
  int mean_ = getCurMean();
  // float val_ = atan((mean_ - this->oldMean) / 1024.) / (PI / 2.);
  float val_ = mean_ - this->oldMean;

  this->oldMean = mean_;

  return val_;
  // return mean_;
}

float DataPoint::getCurMean() {
  float mean_ = 0.0f;
  for (int i = 0; i < NMEAN; i++) {
    mean_ += this->dataCollect[i];
  }
  mean_ /= (float)NMEAN;
  return mean_;
}
