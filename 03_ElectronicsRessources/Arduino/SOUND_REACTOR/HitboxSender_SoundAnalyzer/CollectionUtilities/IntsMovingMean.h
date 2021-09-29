#ifndef _INTS_MOVING_MEAN_
#define _INTS_MOVING_MEAN_

class IntsMovingMean
{
private:
    int N; // size moving mean
    int * dataCollect;
public:
    IntsMovingMean(int N_);
    ~IntsMovingMean();

    void resetCollect(int valReset_);
    void pushVal(int val_);
    float getMovingMean();
};

IntsMovingMean::IntsMovingMean(int N_)
{
    this->N = N_;
    this->dataCollect = new int[this->N];
    this->resetCollect(0); // default reset to 0
}

IntsMovingMean::~IntsMovingMean()
{
    delete[] this->dataCollect;
}

void IntsMovingMean::resetCollect(int valReset_) {
    for(int i=0; i<this->N; i++) {
        this->dataCollect[i] = valReset_;
    }
}

void IntsMovingMean::pushVal(int val_) {
    for(int i=0; i<this->N-1; i++) {
        this->dataCollect[i] = this->dataCollect[i+1]; // shift collection
    }
    this->dataCollect[this->N-1] = val_;
}

float IntsMovingMean::getMovingMean() {
    float mean_ = 0.0f;
    for (int i = 0; i < this->N; i++)
    {
      mean_ += this->dataCollect[i];
    }
    mean_ /= this->N;

    return mean_;
}

#endif