#ifndef _BAR_MOVING_UP_
#define _BAR_MOVING_UP_

#include "../_SCENE/Animation.h"
#include "../_SHAPES/SimpleRectangle.h"

class BarMovingUp : public Animation
{
private:
    SimpleRectangle simpleRect;
public:
    BarMovingUp();
    ~BarMovingUp();

    void trigAnimation();
    void update();
};

BarMovingUp::BarMovingUp() : Animation(), simpleRect(0, 0, ledScreen.cols, 10, RED)
{
    Serial.println("Constructor BarMovingUp");
}

BarMovingUp::~BarMovingUp()
{
    Serial.println("Destructor BarMovingUp");
}

void BarMovingUp::trigAnimation()
{
    this->simpleRect.y = -this->simpleRect.getHeight();
    this->simpleRect.scaleY = this->intensity;
    this->simpleRect.moveTo(0, ledScreen.rows, 500 * this->rate);
}

void BarMovingUp::update()
{
    if(this->simpleRect.getIsMoving()) {
        this->simpleRect.update();
    }
}

#endif