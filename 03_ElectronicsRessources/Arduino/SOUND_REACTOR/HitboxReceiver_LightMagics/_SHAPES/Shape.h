#ifndef _SHAPE_
#define _SHAPE_

#include "../global.h" // useless ?

class Shape
{
private:
    // moveTo() variables
    bool isMoving = false;
    unsigned long timerMove0;
    unsigned int dTimeMove;
    int x0; // start
    int y0;
    int x1; // stop
    int y1;

    // scaleTo() variables
    bool isScaling = false;
    unsigned int dTimeScale;
    unsigned long timerScale0;
    float scaleX0 = 1.0f; // scale from
    float scaleY0 = 1.0f; // scale from
    float scaleX1 = 1.0f; // scale to
    float scaleY1 = 1.0f; // scale to

public:
    Shape(int x_, int y_, int color_);
    ~Shape();

    int x;      // unit defined by child class (pix or mm)
    int y;
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    float offsetX = 0.0f; // 0.0 to 1.0 (or more, or less)
    float offsetY = 0.0f;
    int color = BLACK0;
    
    void moveTo(int x1_, float y1_, int time_);
    void scaleTo(float scaleX1_, float scaleY1_, int time_);

    bool getIsMoving(){
        return this->isMoving;
    };

    void update();
};

Shape::Shape(int x_ = 0, int y_ = 0, int color_ = BLACK0) : x(x_), y(y_), color(color_)
{
    Serial.println("Shape Constructor");    
}

Shape::~Shape()
{
    Serial.println("Shape Destructor");    
}

void Shape::update()
{
    if (this->isMoving)
    {
        if (millis() - this->timerMove0 < this->dTimeMove)
        {
            float r_ = (millis() - this->timerMove0) / (float)(this->dTimeMove); // ratio
            this->x = this->x0 + r_ * (this->x1 - this->x0);
            this->y = this->y0 + r_ * (this->y1 - this->y0);
        }
        else
        {
            this->x = this->x1;
            this->y = this->y1;
            this->isMoving = false;
        }
    }

    if (this->isScaling)
    {
        if (millis() - this->timerScale0 < this->dTimeScale)
        {
            float r_ = (millis() - this->timerScale0) / (float)(this->dTimeScale);
            this->scaleX = this->scaleX0 + r_ * (this->scaleX1 - this->scaleX0);
            this->scaleY = this->scaleY0 + r_ * (this->scaleY1 - this->scaleY0);
        }
        else
        {
            this->scaleX = this->scaleX1;
            this->scaleY = this->scaleY1;
            this->isScaling = false;
        }
    }
}

void Shape::moveTo(int x1_, float y1_, int time_)
{
    this->isMoving = true;
    this->dTimeMove = time_;
    this->timerMove0 = millis();
    this->x0 = this->x;
    this->y0 = this->y;
    this->x1 = x1_;
    this->y1 = y1_;
}

void Shape::scaleTo(float scaleX1_, float scaleY1_, int time_)
{
    this->isScaling = true;
    this->dTimeScale = time_;
    this->timerScale0 = millis();
    this->scaleX0 = this->scaleX;
    this->scaleY0 = this->scaleY;
    this->scaleX1 = scaleX1_;
    this->scaleY1 = scaleY1_;
}

#endif