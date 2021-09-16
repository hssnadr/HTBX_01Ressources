#ifndef _SPLIT_LINE_FOLLOWER_H_
#define _SPLIT_LINE_FOLLOWER_H_

#include "ShapeRectangle.h"

class SplitLineFollower
{
private:
    ShapeRectangle *targetUp;
    ShapeRectangle *targetDown;
    ShapeRectangle *curTarget = nullptr;

    void setTarget(ShapeRectangle *curTarget_);
    void removeTarget();
public:
    SplitLineFollower();
    ~SplitLineFollower();

    int argument;  // test

    void setImpact(int x_, int y_);
};

SplitLineFollower::SplitLineFollower()
{
    this->targetUp = new ShapeRectangle(ledScreen.width/4., ledScreen.height/2., ledScreen.width/2., ledScreen.height/2.);
    this->targetDown = new ShapeRectangle(ledScreen.width/4., ledScreen.height/2., ledScreen.width/2., 0);

    this->targetUp->setColor(BLUE);
    this->targetDown->setColor(BLUE);
    this->targetUp->setScale(0.1, 1);
    this->targetDown->setScale(0.1, 1);

    this->setTarget(this->targetUp);
}

SplitLineFollower::~SplitLineFollower()
{
}

void SplitLineFollower::setTarget(ShapeRectangle *curTarget_) {
    this->curTarget = curTarget_;
    this->curTarget->setColor(RED);
}

void SplitLineFollower::removeTarget() {
    this->curTarget->setColor(BLUE);
    this->curTarget = nullptr;
}

void SplitLineFollower::setImpact(int x_, int y_) {
    // if(this->curTarget) {
    //     this->curTarget->getWidth()
    // }
}


#endif