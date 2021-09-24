#ifndef _SHAPE_CIRCLE_H_
#define _SHAPE_CIRCLE_H_

#include <Arduino.h>
#include "global.h"

class ShapeCircle
{
private:
    int posX; // mm
    int posY; // mm
    int radius;
    int color;
    int lifetime = -1; // ms
    float scale = 1.0f;

    // scaleTo() variables
    bool isScaling = false;
    unsigned int dTimeScale;
    unsigned long timerScale0;
    float scale1 = 1.0f; // scale to

    bool isMoving = false;
    long timerMove0;
    int dTimeMove;
    int posX1;
    int posY1;

public:
    ShapeCircle(int x0_, int y0_, int rad_, int color_);
    ~ShapeCircle();

    void setColor(int color_);

    void update();
    void moveTo(float x_, float y_, int time_);
    void scaleTo(float scale1_, int time_);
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

void ShapeCircle::setColor(int color_)
{
    this->color = color_;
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

    if (this->isScaling)
    {
        if (millis() - this->timerScale0 < this->dTimeScale)
        {
            float r_ = (millis() - this->timerScale0) / (float)(this->dTimeScale);
            this->scale = this->scale + r_ * (this->scale1 - this->scale);
        }
        else
        {
            this->scale = this->scale1;
            this->isScaling = false;
        }
    }

    if(this->scale > 0) {
        ledScreen.drawCircle(this->posX, this->posY, this->radius * this->scale, this->color);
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

void ShapeCircle::scaleTo(float scale1_, int time_)
{
    this->isScaling = true;
    this->dTimeScale = time_;
    this->timerScale0 = millis();
    this->scale1 = scale1_;
}

#endif