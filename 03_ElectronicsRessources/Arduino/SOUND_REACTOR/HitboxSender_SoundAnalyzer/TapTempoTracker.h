#ifndef _TAP_TEMPO_TRACKER_
#define _TAP_TEMPO_TRACKER_

#include "CollectionUtilities/FloatsMovingMean.h"

class TapTempoTracker
{
private:
    int N;
    FloatsMovingMean *tempoTracker;
    float oldTap = -1;

public:
    TapTempoTracker(int N_);
    ~TapTempoTracker();

    void setTap(float curSecond_, float minDelay_);
    float meanTempoSec
};

TapTempoTracker::TapTempoTracker(int N_)
{
    this->N = N_;
    tempoTracker = new FloatsMovingMean(this->N);
    tempoTracker->resetCollect(-1); // reset vals to -1
}

TapTempoTracker::~TapTempoTracker()
{
    delete tempoTracker;
}

void TapTempoTracker::setTap(float curSecond_, float minDelay_)
{
    // Add by argument to avoid slow down
    if (this->oldTap != -1)
    {
        if (curSecond_ - this->oldTap > minDelay_)
        {
            this->tempoTracker->pushVal(curSecond_ - this->oldTap);
            this->oldTap = curSecond_;
        }
    } else {
        this->oldTap = curSecond_;
    }
}

#endif