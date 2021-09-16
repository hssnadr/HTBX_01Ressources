#ifndef _SHAPE_RECT_H_
#define _SHAPE_RECT_H_

#include <Arduino.h>
#include "global.h"
// #include "NeopixelUtilities.h"

class ShapeRectangle
{
private:
    int width;          // mm
    int height;         // mm
    float angle = 0.0f; // rad
    int x0;             // reference point X
    int y0;             // reference point Y
    int offsetX;        // mm
    int offsetY;        // mm
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    int color = BLACK0;

    // moveTo() variables
    bool isMoving = false;
    long timerMove0;
    int dTimeMove;
    int x1;
    int y1;
    
    // scaleTo() variables
    bool isScaling = false;
    unsigned int dTimeScale;
    unsigned long timerScale0;
    float scaleX1 = 1.0f; // scale to 
    float scaleY1 = 1.0f; // scale to

    void drawRectangle();

public:
    ShapeRectangle(int width_, int height_, int x0_, int y0_);
    ~ShapeRectangle();

    void setOffset(int offsetX_, int offsetY_);
    void setAngle(float angle_);
    void setColor(int color_);
    void setScale(float scaleX_, float scaleY_);

    int getWidth();
    int getHeight();

    void moveTo(int x1_, float y1_, int time_);
    void scaleTo(float scaleX1_, float scaleY1_, int time_);

    void update();
};

ShapeRectangle::ShapeRectangle(int width_, int height_, int x0_, int y0_)
{
    this->width = width_;
    this->height = height_;
    this->x0 = x0_;
    this->y0 = y0_;
}

ShapeRectangle::~ShapeRectangle()
{
}

void ShapeRectangle::setOffset(int offsetX_, int offsetY_)
{
    this->offsetX = offsetX_;
    this->offsetY = offsetY_;
}

void ShapeRectangle::setAngle(float angle_)
{
    this->angle = angle_;
}

void ShapeRectangle::setColor(int color_)
{
    this->color = color_;
}

void ShapeRectangle::setScale(float scaleX_, float scaleY_){
    this->scaleX = scaleX_;
    this->scaleY = scaleY_;
}

int ShapeRectangle::getWidth(){
    return this->width * this->scaleX;
}

int ShapeRectangle::getHeight(){
    return this->height * this->scaleY;
}

void ShapeRectangle::update()
{
    if (this->isMoving)
    {
        if (millis() - this->timerMove0 < this->dTimeMove)
        {
            float r_ = (millis() - this->timerMove0) / (float)(this->dTimeMove); // ratio
            this->x0 = this->x0 + r_ * (this->x1 - this->x0);
            this->y0 = this->y0 + r_ * (this->y1 - this->y0);
        }
        else
        {
            this->x0 = this->x1;
            this->y0 = this->y1;
            this->isMoving = false;
        }
    }

    if(this->isScaling) {
        if (millis() - this->timerScale0 < this->dTimeScale)
        {
            float r_ = (millis() - this->timerScale0) / (float)(this->dTimeScale);
            this->scaleX = this->scaleX + r_ * (this->scaleX1 - this->scaleX);
            this->scaleY = this->scaleY + r_ * (this->scaleY1 - this->scaleY);
        }
        else
        {
            this->scaleX = this->scaleX1;
            this->scaleY = this->scaleY1;
            this->isScaling = false;
        }
    }

    this->drawRectangle();
}

void ShapeRectangle::drawRectangle()
{
    // Apply scale
    int width_ = this->width * this->scaleX;
    int height_ = this->height * this->scaleY;
    int offsetX_ = this->offsetX * this->scaleX;
    int offsetY_ = this->offsetY * this->scaleY;

    // Draw rectangle
    for (int i = 0; i < height_; i += ledScreen.res)
    {
        int di_ = i - offsetY_;
        int dx0_ = this->x0 - di_ * sin(this->angle);
        int dy0_ = this->y0 + di_ * cos(this->angle);
        ledScreen.drawSegmentOffset(dx0_, dy0_, this->angle, width_, offsetX_, this->color);
    }
}

void ShapeRectangle::moveTo(int x1_, float y1_, int time_)
{
    this->isMoving = true;
    this->dTimeMove = time_;
    this->timerMove0 = millis();
    this->x1 = x1_;
    this->y1 = y1_;
}

void ShapeRectangle::scaleTo(float scaleX1_, float scaleY1_, int time_)
{
    this->isScaling = true;
    this->dTimeScale = time_;
    this->timerScale0 = millis();
    this->scaleX1 = scaleX1_;
    this->scaleY1 = scaleY1_;
}

#endif