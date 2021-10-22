#ifndef _ANIMATION_
#define _ANIMATION_

#include "../global.h" // useless ?

class Animation
{
protected:
    int color = BLACK0;
    float rate = 0.5f;      // [0.0f, 1.0f]
    float intensity = 0.5f; // [0.0f, 1.0f]
public:
    Animation();
    ~Animation();

    void setColor(int color_)
    {
        this->color = color_;
    }
    void setRate(float rate_);
    void setIntensity(float intensity_);

    void trigAnimation();
    void update();
};

Animation::Animation()
{
    Serial.println("Constructor Animation");
}

Animation::~Animation()
{
    Serial.println("Destructor Animation");
}

void Animation::setRate(float rate_)
{
    if (rate_ < 0.0f)
    {
        rate_ = 0.0f;
    }
    if (rate_ > 1.0f)
    {
        rate_ = 1.0f;
    }
    this->rate = rate_;
}

void Animation::setIntensity(float intensity_)
{
    if (intensity_ < 0.0f)
    {
        intensity_ = 0.0f;
    }
    if (intensity_ > 1.0f)
    {
        intensity_ = 1.0f;
    }
    this->intensity = intensity_;
}

void Animation::update() {
    // define in children
}

void Animation::trigAnimation() {
    // define in children
}

#endif