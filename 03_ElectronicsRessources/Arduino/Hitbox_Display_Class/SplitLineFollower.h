#ifndef _SPLIT_LINE_FOLLOWER_H_
#define _SPLIT_LINE_FOLLOWER_H_

#include <Arduino.h>
#include "ShapeSimpleRectangle.h"

class SplitLineFollower
{
private:
    ShapeSimpleRectangle *targetUpLeft;
    ShapeSimpleRectangle *targetUpRight;
    ShapeSimpleRectangle *targetDownLeft;
    ShapeSimpleRectangle *targetDownRight;
    ShapeSimpleRectangle *curTarget = nullptr;

    void setTarget(ShapeSimpleRectangle *curTarget_);

    float x; // centered position
    float y;
    int widthTarget;
    float scaleOff = 0.1f;

    int colorOff = BLUE;
    int colorOn = RED;

    long timerMov0;
    int dTimeMov = 1000;
    float speed = 0.01; // px/ms ?

    bool isTarget = false;
    long timerTarget0;
    int dTimeTarget = 500;

public:
    SplitLineFollower();
    ~SplitLineFollower();

    void setImpact(int x_, int y_);
    void update();

    void removeTarget(); // test public
};

SplitLineFollower::SplitLineFollower()
{
    this->x = ledScreen.cols / 2.; // init pos
    this->y = ledScreen.rows / 2.; // fix
    this->widthTarget = ledScreen.cols / 6.;

    // Up Left
    this->targetUpLeft = new ShapeSimpleRectangle(this->x, this->y, this->widthTarget, ledScreen.cols / 2., this->colorOff);
    this->targetUpLeft->offsetX = 1.0;

    // Up Right
    this->targetUpRight = new ShapeSimpleRectangle(this->x, this->y, this->widthTarget, ledScreen.cols / 2., this->colorOff);

    // Down Left
    this->targetDownLeft = new ShapeSimpleRectangle(this->x, this->y, this->widthTarget, ledScreen.cols / 2., this->colorOff);
    this->targetDownLeft->offsetX = 1.0;
    this->targetDownLeft->offsetY = 1.0;

    // Down Right
    this->targetDownRight = new ShapeSimpleRectangle(this->x, this->y, this->widthTarget, ledScreen.cols / 2., this->colorOff);
    this->targetDownRight->offsetY = 1.0;

    this->targetUpLeft->scaleX = this->scaleOff;
    this->targetUpRight->scaleX = this->scaleOff;
    this->targetDownLeft->scaleX = this->scaleOff;
    this->targetDownRight->scaleX = this->scaleOff;

    // this->setTarget(this->targetUpLeft); // test
    timerMov0 = millis();
}

SplitLineFollower::~SplitLineFollower()
{
    delete this->targetUpLeft;
    delete this->targetUpRight;
    delete this->targetDownLeft;
    delete this->targetDownRight;
}

void SplitLineFollower::setTarget(ShapeSimpleRectangle *curTarget_)
{
    this->curTarget = curTarget_;
    this->curTarget->color = this->colorOn;
    this->curTarget->scaleTo(1, 1, 666); // test
}

void SplitLineFollower::removeTarget()
{
    this->curTarget->color = this->colorOff;
    this->curTarget->scaleTo(this->scaleOff, 1, 500);
    this->curTarget = nullptr;

    // Not optimized
    this->targetUpLeft->color = this->colorOff;
    this->targetUpRight->color = this->colorOff;
    this->targetDownLeft->color = this->colorOff;
    this->targetDownRight->color = this->colorOff;
}

void SplitLineFollower::setImpact(int x_, int y_)
{
    // if(this->curTarget) {
    //     this->curTarget->getWidth()
    // }
}

void SplitLineFollower::update()
{
    if (millis() - this->timerMov0 > this->dTimeMov)
    {
        // Reset
        this->timerMov0 = millis();
        if (this->isTarget)
        {
            this->removeTarget();
            this->isTarget = false;
        } else {
            // New target ?
            this->isTarget = random(100) > 50;
        }

        if (this->isTarget)
        {
            // YES = DISPLAY TARGETS
            this->dTimeMov = this->dTimeTarget;

            int rand_ = random(40)/10;
            switch(rand_) {
                case 0:
                    this->setTarget(this->targetUpLeft);
                    this->targetUpRight->color = this->colorOn; // aesthetic
                    break;
                case 1:
                    this->setTarget(this->targetUpRight);
                    this->targetUpLeft->color = this->colorOn; // aesthetic
                    break;
                case 2:
                    this->setTarget(this->targetDownLeft);
                    this->targetDownRight->color = this->colorOn; // aesthetic
                    break;
                case 3:
                    this->setTarget(this->targetDownRight);
                    this->targetDownLeft->color = this->colorOn; // aesthetic
                    break;
                default :
                    this->setTarget(this->targetUpLeft);
                    this->targetUpRight->color = this->colorOn; // aesthetic
                    break;
            }
        }
        else
        {
            // NO = MOVE TARGETS
            
            // New pos
            float newX_ = 0.0f;
            if(this->x > ledScreen.cols/2.) {
                newX_ = ledScreen.cols / 2. - random(this->widthTarget);
            } else {
                newX_ = ledScreen.cols / 2. + random(this->widthTarget);
            }
            this->dTimeMov = abs(this->x - newX_) / this->speed;
            this->x = newX_;

            // Move targets
            this->targetUpLeft->moveTo(this->x, this->y, this->dTimeMov);
            this->targetUpRight->moveTo(this->x, this->y, this->dTimeMov);
            this->targetDownLeft->moveTo(this->x, this->y, this->dTimeMov);
            this->targetDownRight->moveTo(this->x, this->y, this->dTimeMov);
        }
    }

    this->targetUpLeft->update();
    this->targetUpRight->update();
    this->targetDownLeft->update();
    this->targetDownRight->update();
}

#endif