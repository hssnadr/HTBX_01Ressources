#ifndef _SHAPE_SIMPLE_RECTANGLE_
#define _SHAPE_SIMPLE_RECTANGLE_

#include "Shape.h"

class SimpleRectangle : public Shape
{
private:
    int width; // pix
    int height;

    void draw();

public:
    SimpleRectangle(int x_, int y_, int width_, int height_, int color_);
    ~SimpleRectangle();

    float getWidth() {
        return this->width * this->scaleX;
    };
    float getHeight() {
        return this->height * this->scaleY;
    };

    void update();
};

SimpleRectangle::SimpleRectangle(int x_, int y_, int width_, int height_, int color_) : Shape(x_, y_, color_), width(width_), height(height_)
{
    Serial.println("SimpleRectangle Constructor");
}

SimpleRectangle::~SimpleRectangle()
{
    Serial.println("SimpleRectangle Destructor");
}

void SimpleRectangle::update()
{
    Shape::update(); // update animation
    this->draw();
}

void SimpleRectangle::draw()
{
    int truWidth_ = (int)this->width * this->scaleX;
    int truHeight_ = (int)this->height * this->scaleY;
    int truStartX_ = this->x - this->offsetX * truWidth_;
    int truStartY_ = this->y - this->offsetY * truHeight_;

    for (int i = truStartY_; i < truStartY_ + truHeight_; i++)
    {
        ledScreen.hLine(i, truStartX_, truStartX_ + truWidth_, this->color);
    }
}

#endif