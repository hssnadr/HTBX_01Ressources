#ifndef _FLOATS_MOVING_MEAN_
#define _FLOATS_MOVING_MEAN_

class FloatsMovingMean
{
private:
    int N; // size moving mean
    float * dataCollect;
public:
    FloatsMovingMean(int N_);
    ~FloatsMovingMean();

    void resetCollect(float valReset_);
    void pushVal(float val_);
    float getMovingMean();
};

FloatsMovingMean::FloatsMovingMean(int N_)
{
    this->N = N_;
    this->dataCollect = new float[this->N];
    this->resetCollect(0); // default reset to 0
}

FloatsMovingMean::~FloatsMovingMean()
{
    delete[] this->dataCollect;
}

void FloatsMovingMean::resetCollect(float valReset_) {
    for(int i=0; i<this->N; i++) {
        this->dataCollect[i] = valReset_;
    }
}

void FloatsMovingMean::pushVal(float val_) {
    for(int i=0; i<this->N-1; i++) {
        this->dataCollect[i] = this->dataCollect[i+1]; // shift collection
    }
    this->dataCollect[this->N-1] = val_;
}

float FloatsMovingMean::getMovingMean() {
    float mean_ = 0.0f;
    for (int i = 0; i < this->N; i++)
    {
      mean_ += this->dataCollect[i];
    }
    mean_ /= this->N;

    return mean_;
}

#endif