#ifndef _ANIM_SPARKLES_
#define _ANIM_SPARKLES_

#include "../_SCENE/Animation.h"
#include "../_SHAPES/SimpleRectangle.h"

class Sparkles : public Animation
{
private:
    bool isAnim = false;

public:
    Sparkles();
    ~Sparkles();

    void trigIn();
    void trigOut();
    void update();
};

Sparkles::Sparkles()
{
}

Sparkles::~Sparkles()
{
}

void Sparkles::trigIn()
{
    this->isAnim = true;
}

void Sparkles::trigOut()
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