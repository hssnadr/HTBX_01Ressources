#include "ArrayUtilities.h"
#include <Arduino.h> // for serial debug

int getIntsMin(int *array_, int size_)
{
  int min_ = array_[0];
  for (int i = 0; i < size_; i++)
  {
    if (array_[i] < min_)
    {
      min_ = array_[i];
    }
  }
  return min_;
}

int getIntsMax(int *array_, int size_)
{
  int max_ = array_[0];
  for (int i = 0; i < size_; i++)
  {
    if (array_[i] > max_)
    {
      max_ = array_[i];
    }
  }
  return max_;
}

int getIntsRange(int *array_, int size_)
{
  int range_ = getIntsMax(array_, size_) - getIntsMin(array_, size_);
  return range_;
}

float getIntsMean(int *array_, int size_)
{
  float mean_ = 0.0f;
  for (int i = 0; i < size_; i++)
  {
    mean_ += float(array_[i]) / size_;
  }
  return mean_;
}

int ** initInts2(int rows_, int cols_)
{
  int ** ints2_ = new int *[cols_];
  for (int i = 0; i < cols_; i++)
  {
    ints2_[i] = new int[rows_];
    for (int j = 0; j < rows_; j++)
      ints2_[i][j] = 0.0;
  }
  return ints2_;
}


//--------------------------------------------------
//--------------------------------------------------

float getFloatsMin(float *array_, int size_)
{
  float min_ = array_[0];
  for (int i = 0; i < size_; i++)
  {
    if (array_[i] < min_)
    {
      min_ = array_[i];
    }
  }
  return min_;
}

float getFloatsMax(float *array_, int size_)
{
  float max_ = array_[0];
  for (int i = 0; i < size_; i++)
  {
    if (array_[i] > max_)
    {
      max_ = array_[i];
    }
  }
  return max_;
}

float sumFloats(float *array_, int size_)
{
  float sum_ = 0.0f;
  for (int i = 0; i < size_; i++)
  {
    sum_ += array_[i];
  }
  return sum_;
}

float getFloatsMaxIndex(float *array_, int size_)
{
  int ind_ = 0;
  float max_ = array_[ind_];
  for (int i = 0; i < size_; i++)
  {
    if (array_[i] > max_)
    {
      ind_ = i;
    }
  }
  return ind_;
}

float * doublesToFloatsArray(double * doubles_, int size_)
{
  float * floats_ = new float[size_];
  for (int i = 0; i < size_; i++)
  {
    floats_[i] = (float)doubles_[i];
  }
  return floats_;
}

float ** initFloats2(int rows_, int cols_)
{
  float ** floats2_ = new float *[cols_];
  for (int i = 0; i < cols_; i++)
  {
    floats2_[i] = new float[rows_];
    for (int j = 0; j < rows_; j++)
      floats2_[i][j] = 0.0;
  }
  return floats2_;
}

float getFloats2Min(float **array_, int rows_, int cols_)
{
  float min_ = array_[0][0];
  for (int i = 0; i < cols_; i++)
  {
    for (int j = 0; j < rows_; j++)
    {
      if (min_ > array_[i][j])
      {
        min_ = array_[i][j];
      }
    }
  }
  return min_;
}

float getFloats2Max(float **array_, int rows_, int cols_)
{
  float max_ = array_[0][0];
  for (int i = 0; i < cols_; i++)
  {
    for (int j = 0; j < rows_; j++)
    {
      if (max_ < array_[i][j])
      {
        max_ = array_[i][j];
      }
    }
  }
  return max_;
}

//--------------------------------------------------
//--------------------------------------------------

double ** initDoubles2(int rows_, int cols_)
{
  double ** doubles2_ = new double *[cols_];
  for (int i = 0; i < cols_; i++)
  {
    doubles2_[i] = new double[rows_];
    for (int j = 0; j < rows_; j++) {
      doubles2_[i][j] = 0.0f;
    }
  }
  return doubles2_;
}

double getDoubles2Min(double **array_, int rows_, int cols_)
{
  double min_ = array_[0][0];
  for (int i = 0; i < cols_; i++)
  {
    for (int j = 0; j < rows_; j++)
    {
      if (min_ > array_[i][j])
      {
        min_ = array_[i][j];
      }
    }
  }
  return min_;
}

double getDoubles2Max(double **array_, int rows_, int cols_)
{
  double max_ = array_[0][0];
  for (int i = 0; i < cols_; i++)
  {
    for (int j = 0; j < rows_; j++)
    {
      if (max_ < array_[i][j])
      {
        max_ = array_[i][j];
      }
    }
  }
  return max_;
}
