#ifndef _DATAPOINT_H_
#define _DATAPOINT_H_

#define NMEAN 10

class DataPoint
{
  private:
    int curRawVal;
    
    int dataCollect[NMEAN];
    int curIndex = 0;
    float curMean;
    float oldMean;

    float getCurMean();

  public:
    DataPoint();
    ~DataPoint();
    void pushVal(int val_);
    float getVal();
};

#endif /* _DATAPOINT_H_ */
