#ifndef _FLOATS_WINDOW_RANGER_
#define _FLOATS_WINDOW_RANGER_

#include <limits>

class FloatsWindowRanger
{
private:
    int N;
    int curIndex;

    float curMin;
    float curMax;
    void reset();

public:
    FloatsWindowRanger(int N_);
    ~FloatsWindowRanger();

    void pushVal(float val_);
    float minWindow = 0.0f;
    float maxWindow = 0.0f;
    float getMeanWindow();
};

FloatsWindowRanger::FloatsWindowRanger(int N_)
{
    this->N = N_;
    this->reset();
}

FloatsWindowRanger::~FloatsWindowRanger()
{
    
}

void FloatsWindowRanger::reset() {
    this->curIndex = 0;
    this->curMin = std::numeric_limits<float>::min();
    this->curMax = std::numeric_limits<float>::max();
}

void FloatsWindowRanger::pushVal(float val_)
{
    // update range
    if(val_ < this->curMin) {
        this->curMin = val_;
    }
    if(val_ > this->curMax) {
        this->curMax = val_;
    }
    
    // update index and set new range if window is filled
    this->curIndex++;
    if(this->curIndex >= this->N) {
        // update range
        this->minWindow = this->curMin;
        this->maxWindow = this->curMax;
        // reset
        this->reset();
    }
}

float FloatsWindowRanger::getMeanWindow() {
    return (this->maxWindow - this->minWindow) / 2.;
}

#endif