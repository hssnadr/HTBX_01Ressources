#ifndef _ANIM_SPARKLES_
#define _ANIM_SPARKLES_

#include "../_SCENE/Animation.h"

class Sparkles : public Animation
{
private:
    bool isAnim = false;

public:
    Sparkles(/* args */);
    ~Sparkles();

    void trigAnimation();
    void stopAnimation();
    void update();
};

Sparkles::Sparkles(/* args */)
{
}

Sparkles::~Sparkles()
{
}

void Sparkles::trigAnimation()
{
    this->isAnim = true;
}

void Sparkles::stopAnimation()
{
    this->isAnim = false;
}

void Sparkles::update()
{
    if (this->isAnim)
    {
        for(int i=0; i<100*this->intensity; i++) {
            ledScreen.setPixColor(random(ledScreen.rows), random(ledScreen.cols), WHITE255);
        }
    }
}

#endif