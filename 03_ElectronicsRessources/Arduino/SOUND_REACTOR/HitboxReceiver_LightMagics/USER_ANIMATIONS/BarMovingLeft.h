#ifndef _BAR_MOVING_LEFT_
#define _BAR_MOVING_LEFT_

#include "../_SCENE/Animation.h"
#include "../_SHAPES/SimpleRectangle.h"

class BarMovingLeft : public Animation
{
private:
    SimpleRectangle simpleRect;
public:
    BarMovingLeft();
    ~BarMovingLeft();

    void trigAnimation();
    void update();
};

BarMovingLeft::BarMovingLeft() : Animation(), simpleRect(0, 0, 10, ledScreen.height, BLUE)
{
    Serial.println("Constructor BarMovingLeft");
}

BarMovingLeft::~BarMovingLeft()
{
    Serial.println("Destructor BarMovingLeft");
}

void BarMovingLeft::trigAnimation()
{
    this->simpleRect.x = -this->simpleRect.getWidth();
    // this->simpleRect.scaleX = this->intensity;
    this->simpleRect.moveTo(ledScreen.cols, 0, 500);
}

void BarMovingLeft::update()
{
    if(this->simpleRect.getIsMoving()) {
        this->simpleRect.update();
    }
}

#endif