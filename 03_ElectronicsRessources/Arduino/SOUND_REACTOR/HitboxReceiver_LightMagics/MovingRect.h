#ifndef _SCENE_MOVING_RECT_
#define _SCENE_MOVING_RECT_

#include "global.h"
#include "ShapeRectangle.h"

class MovingRect
{
private:
    ShapeRectangle *rectangle;
    int color;

    int dTimeAnim = 1000;
    long timerAnim;
    int switch2Anim = 0;

    bool isAction = false;

    void goUp();
    void goDown();
    void goLeft();
    void goRight();

public:
    MovingRect(int color_);
    ~MovingRect();

    void update();
    void trigAction();
    void controlAction(int cc_);
};

MovingRect::MovingRect(int color_)
{
    int wRect_ = ledScreen.width;
    int hRect_ = ledScreen.height / 5;
    this->timerAnim = millis();
    this->color = color_;

    rectangle = new ShapeRectangle(wRect_, hRect_, 0, -hRect_);
    rectangle->setOffset(wRect_ / 2., hRect_ / 2.); // position from middle
    rectangle->setColor(this->color);
}

MovingRect::~MovingRect()
{
    delete rectangle;
}

void MovingRect::update()
{
    if (this->isAction)
    {
        if (millis() - this->timerAnim > this->dTimeAnim + 2)
        {
            this->timerAnim = millis();
            this->dTimeAnim = random(600, 1000);
            this->switch2Anim = random(40);
            this->switch2Anim /= 10;

            switch (this->switch2Anim)
            {
            case 0:
                this->goUp();
                break;
            case 1:
                this->goDown();
                break;
            case 2:
                this->goLeft();
                break;
            case 3:
                this->goRight();
                break;
            default:
                this->goUp();
                break;
            }
        }
    }

    rectangle->update();
}

void MovingRect::trigAction()
{
    this->goUp();
}

void MovingRect::controlAction(int cc_)
{
    if (!this->isAction)
    {
        if (cc_ > 0)
        {
            this->dTimeAnim = 600 + 400 * cc_ / 100.0f;
            this->isAction = true;
        }
        else
        {
            this->isAction = false;
        }
    }
}

void MovingRect::goUp()
{
    this->rectangle->setScale(1, 0.5 + random(50) / 100.);
    this->rectangle->width = 2 * ledScreen.width;
    this->rectangle->height = ledScreen.height / 5;
    this->rectangle->setOffset(this->rectangle->width / 2., this->rectangle->height / 2.);

    this->rectangle->setPosition(ledScreen.width / 2., -this->rectangle->height);
    this->rectangle->setAngle(PI / 5.);

    this->rectangle->moveTo(ledScreen.width / 2., ledScreen.height + this->rectangle->height, this->dTimeAnim);
    this->rectangle->scaleTo(1, random(100) / 100., this->dTimeAnim);
}

void MovingRect::goDown()
{
    this->rectangle->setScale(1, 0.5 + random(50) / 100.);
    this->rectangle->width = 2 * ledScreen.width;
    this->rectangle->height = ledScreen.height / 5;
    this->rectangle->setOffset(this->rectangle->width / 2., this->rectangle->height / 2.);

    this->rectangle->setPosition(ledScreen.width / 2., ledScreen.height + this->rectangle->height);
    this->rectangle->setAngle(PI / 5.);

    this->rectangle->moveTo(ledScreen.width / 2., -this->rectangle->height, this->dTimeAnim);
    this->rectangle->scaleTo(1, random(100) / 100., this->dTimeAnim);
}

void MovingRect::goLeft()
{
    this->rectangle->setScale(random(100) / 100., 1);
    this->rectangle->width = ledScreen.width / 6.;
    this->rectangle->height = ledScreen.height;
    this->rectangle->setOffset(0, 0);

    this->rectangle->setPosition(ledScreen.width, 0);
    this->rectangle->setAngle(0);
    this->rectangle->moveTo(-this->rectangle->width, 0, this->dTimeAnim);
    this->rectangle->scaleTo(random(100) / 100., 1, this->dTimeAnim);
}

void MovingRect::goRight()
{
    this->rectangle->setScale(random(100) / 100., 1);
    this->rectangle->width = ledScreen.width / 6.;
    this->rectangle->height = ledScreen.height;
    this->rectangle->setOffset(0, 0);

    this->rectangle->setPosition(-this->rectangle->width, 0);
    this->rectangle->setAngle(0);
    this->rectangle->moveTo(ledScreen.width, 0, this->dTimeAnim);
    this->rectangle->scaleTo(random(100) / 100., 1, this->dTimeAnim);
}

#endif
