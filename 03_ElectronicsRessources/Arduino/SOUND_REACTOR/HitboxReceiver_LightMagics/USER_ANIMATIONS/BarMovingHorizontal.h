#ifndef _BAR_MOVING_HORIZONTAL_
#define _BAR_MOVING_HORIZONTAL_

#include "../_SCENE/Animation.h"
#include "../_SHAPES/SimpleRectangle.h"

class BarMovingHorizontal : public Animation
{
private:
    SimpleRectangle simpleRect; // (12, 15, 56, 45, RED);
public:
    BarMovingHorizontal();
    ~BarMovingHorizontal();

    void trigAnimation();
    void update();
};

BarMovingHorizontal::BarMovingHorizontal() : Animation(), simpleRect(0, 0, 10, ledScreen.rows, RED)
{
    Serial.println("Constructor BarMovingHorizontal");
}

BarMovingHorizontal::~BarMovingHorizontal()
{
    Serial.println("Destructor BarMovingHorizontal");
}

void BarMovingHorizontal::trigAnimation() {
    Serial.println("BarMovingHorizontal::trigAnimation");
    this->simpleRect.y = 0;
    this->simpleRect.scaleY = this->intensity;
    this->simpleRect.moveTo(0, ledScreen.rows, 500 * this->rate);
}

void BarMovingHorizontal::update() {
    if(this->simpleRect.isMoving) {
        this->simpleRect.update();
    }
}

#endif