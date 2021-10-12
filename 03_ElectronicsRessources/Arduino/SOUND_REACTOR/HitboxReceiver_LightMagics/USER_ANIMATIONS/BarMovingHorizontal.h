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
    // int wRect_ = ledScreen.width;
    // int hRect_ = ledScreen.height / 5;
    // this->timerAnim = millis();
    // this->color = color_;

    // rectangle = new ShapeRectangle(wRect_, hRect_, 0, -hRect_);
    // rectangle->setOffset(wRect_ / 2., hRect_ / 2.); // position from middle
    // rectangle->setColor(this->color);
}

BarMovingHorizontal::~BarMovingHorizontal()
{
    Serial.println("Destructor BarMovingHorizontal");
}

#endif