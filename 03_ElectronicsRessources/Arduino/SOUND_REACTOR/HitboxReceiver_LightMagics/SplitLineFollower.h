#ifndef _SPLIT_LINE_FOLLOWER_H_
#define _SPLIT_LINE_FOLLOWER_H_

#include <Arduino.h>
#include "ShapeRectangle.h"

class SplitLineFollower
{
private:
    ShapeRectangle *targetUp;
    ShapeRectangle *targetDown;
    ShapeRectangle *curTarget; // = nullptr;

    void setTarget(ShapeRectangle *curTarget_);
    

public:
    SplitLineFollower();
    ~SplitLineFollower();

    void setImpact(int x_, int y_);
    void begin();
    void update();

    void removeTarget(); // test public
};

SplitLineFollower::SplitLineFollower()
{
    int x0_ = ledScreen.width / 2.;
    targetUp = new ShapeRectangle(ledScreen.width/4., ledScreen.height/2., x0_, ledScreen.height/2.);
    targetDown = new ShapeRectangle(ledScreen.width/4., ledScreen.height/2., x0_, 0);
}

SplitLineFollower::~SplitLineFollower()
{
    // delete targets
}

void SplitLineFollower::begin()
{
    this->targetUp->setColor(BLUE);
    // this->targetUp->update();

    this->targetDown->setColor(BLUE);
    // this->targetDown->update();

    this->targetUp->setScale(0.1, 1);
    this->targetDown->setScale(0.1, 1);

    this->setTarget(this->targetUp); // test
    // this->curTarget->scaleTo(2., 0.5, 2000); // test
}

void SplitLineFollower::setTarget(ShapeRectangle *curTarget_)
{
    this->curTarget = curTarget_;
    this->curTarget->setColor(RED);
    this->curTarget->scaleTo(1, 1, 1000); // test
}

void SplitLineFollower::removeTarget()
{
    this->curTarget->setColor(BLUE);
    this->curTarget = nullptr;
}

void SplitLineFollower::setImpact(int x_, int y_)
{
    // if(this->curTarget) {
    //     this->curTarget->getWidth()
    // }
}

void SplitLineFollower::update()
{
    this->targetUp->update();
    this->targetDown->update();

    // Serial.print("targetUp.getWidth \t");
    // Serial.println(this->targetUp->getWidth());
    // Serial.print("targetDown.getWidth \t");
    // Serial.println(this->targetDown->getWidth());
    // Serial.print("curTarget.getWidth \t");
    // Serial.print(this->curTarget->getWidth());
    // Serial.println();
}

#endif