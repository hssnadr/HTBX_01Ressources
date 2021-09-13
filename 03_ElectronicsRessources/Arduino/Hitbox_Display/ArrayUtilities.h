#ifndef _ARRAYUTILITIES_H_
#define _ARRAYUTILITIES_H_

// ----------------------------------------------------------------------
// ------------------------      ARRAYS      ----------------------------
// ----------------------------------------------------------------------
int getIntsMin(int *array_, int size_);
int getIntsMax(int *array_, int size_);
int getIntsRange(int *array_, int size_);
float getIntsMean(int *array_, int size_);

int ** initInts2(int rows_, int cols_);

float getFloatsMin(float *array_, int size_);
float getFloatsMax(float *array_, int size_);
float sumFloats(float *array_, int size_);
float getFloatsMaxIndex(float *array_, int size_);

float ** initFloats2(int rows_, int cols_);
float getFloats2Min(float **array_, int rows_, int cols_);
float getFloats2Max(float **array_, int rows_, int cols_);

double ** initDoubles2(int rows_, int cols_);
double getDoubles2Min(double ** array_, int rows_, int cols_);
double getDoubles2Max(double ** array_, int rows_, int cols_);

#endif /* _ARRAYUTILITIES_H_ */
