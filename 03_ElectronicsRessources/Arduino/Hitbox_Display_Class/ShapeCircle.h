#ifndef _SHAPE_CIRCLE_H_
#define _SHAPE_CIRCLE_H_

#include <Arduino.h>

class ShapeCircle
{
private:
    int posX; // mm
    int posY; // mm
    int radius;
    int color;
    int lifetime = -1; // ms

    bool isMoving = false;
    long timerMove0;
    int dTimeMove;
    int posX1;
    int posY1;

public:
    ShapeCircle(int x0_, int y0_, int rad_, int color_);
    ~ShapeCircle();

    void update();
    void moveTo(float x_, float y_, int time_);
};

ShapeCircle::ShapeCircle(int x0_, int y0_, int rad_, int color_)
{
    this->posX = x0_;
    this->posY = y0_;
    this->radius = rad_;
    this->color = color_;
}

ShapeCircle::~ShapeCircle()
{
}

void ShapeCircle::update()
{
    if (this->isMoving)
    {
        if (millis() - this->timerMove0 < this->dTimeMove)
        {
            float r_ = (millis() - this->timerMove0) / (float)(this->dTimeMove);
            this->posX = this->posX + r_ * (this->posX1 - this->posX);
            this->posY = this->posY + r_ * (this->posY1 - this->posY);
        }
        else
        {
            this->posX = this->posX1;
            this->posY = this->posY1;
            this->isMoving = false;
        }
    }
}

void ShapeCircle::moveTo(float x_, float y_, int time_)
{
    this->isMoving = true;
    this->dTimeMove = time_;
    this->timerMove0 = millis();
    this->posX1 = x_;
    this->posY1 = y_;
}

#endif