#ifndef _DATAPOINT_H_
#define _DATAPOINT_H_

#define NMEAN 15

class DataPoint
{
  private:
    int curRawVal;
    
    int dataCollect[NMEAN];
    int curIndex = 0;
    int curMean;
    int oldMean;

    int getCurMean();

  public:
    DataPoint();
    ~DataPoint();
    void pushVal(int val_);
    int getVal();
};

#endif /* _DATAPOINT_H_ */
