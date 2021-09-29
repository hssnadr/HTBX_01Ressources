#ifndef _DOUBLE_TIMER_
#define _DOUBLE_TIMER_

class DoubleTimer
{
private:
    int time1 = 200;
    int time2 = 200;
    int period = time1 + time2;
    float ratPeriod1 = time1 / (float)period;
    long timer0 ;
    bool isPeriod1;

public:
    DoubleTimer(int time1_, int time2_);
    ~DoubleTimer();

    void setTime1(int time1_);
    void setTime2(int time2_);
    void setTimers(int time1_, int time2_);
    bool isPeriod1();
};

DoubleTimer::DoubleTimer(int time1_, int time2_)
{
    timer0 = millis();
    this->setTimers(time1_, time2_);
}

DoubleTimer::~DoubleTimer() {

}

void DoubleTimer::setTime1(int time1_)
{
    setTimers(time1_, this->time2);
}

void DoubleTimer::setTime2(int time2_)
{
    setTimers(this->time1, time2_);
}

void DoubleTimer::setTimers(int time1_, int time2_)
{
    this->time1 = time1_;
    this->time2 = time2_;

    if (this->time1 != 0)
    {
        this->period = this->time1 + this->time2;
        this->ratPeriod1 = this->time1 / (float)this->period;
        this->timer0 = millis();
    }
}

bool DoubleTimer::isPeriod1()
{
    if (this->time1 == 0)
    {
        this->isPeriod1 = false;
    }
    else
    {
        long curTime_ = millis();
        int curTimeRatio1000_ = (int)(1000 * (curTime_ - this->timer0) / (float)this->period);

        if (curTimeRatio1000_ % 1000 < (int)(1000 * this->ratPeriod1))
        {
            if (!this->isPeriod1)
            {
                this->isPeriod1 = true;
                this->timer0 = curTime_;
            }
        }
        else
        {
            if (this->time2 != 0)
            {
                this->isPeriod1 = false;
            }
        }
    }

    return this->isPeriod1;
}

#endif