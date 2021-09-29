#ifndef _SEQUENCE_
#define  _SEQUENCE_

class Sequence
{
private:
    int N; // number of steps into sequence
    bool * sequence;

public:
    Sequence(int N_);
    ~Sequence();

    void setStepState(short step_, bool isStep_);
    bool getStepState(short step_);
    void setAllSteps(bool state_);
};

Sequence::Sequence(int N_)
{
    this->N = N_;
    this->sequence = new bool[this->N];

    for (int i = 0; i < this->N; i++)
    {
        this->sequence[i] = false;
    }
}

Sequence::~Sequence()
{
    delete[] this->sequence;
}

void Sequence::setStepState(short step_, bool isStep_)
{
    step_ = constrain(step_, 0, this->N);
    this->sequence[step_] = isStep_;
}

bool Sequence::getStepState(short step_)
{
    return this->sequence[step_];
}

void Sequence::setAllSteps(bool state_)
{
    for (int i = 0; i < this->N; i++)
    {
        this->sequence[i] = state_;
    }
}

#endif