#ifndef _SCENE_DANC_HORIZON_
#define _SCENE_DANC_HORIZON_

#include "global.h"
#include <math.h>
#include "ShapeCircle.h"

class DancingHorizontals
{
private:
    ShapeCircle *circle;

    bool isPopping = true;
    void drawHorizontals(float coef_);
    void poppingCircle(bool isComing_);

    long timerAnim0;
    int dTimeAnim = 1000;
    bool isAnim0 = false;

    long timerCircle0;

public:
    DancingHorizontals();
    ~DancingHorizontals();
    void update();
};

DancingHorizontals::DancingHorizontals()
{
    this->timerAnim0 = millis();
    circle = new ShapeCircle(ledScreen.width / 2, ledScreen.height / 2, 80, RED);
    this->timerCircle0 = millis();
}

DancingHorizontals::~DancingHorizontals()
{
    delete circle;
}

void DancingHorizontals::update()
{
    if (millis() - this->timerAnim0 > dTimeAnim)
    {
        this->isAnim0 = !this->isAnim0;
        
        if(this->isAnim0) {
            dTimeAnim = 500;
        } else {
            dTimeAnim = 1000;
        }

        this->timerAnim0 = millis();
    }

    if (this->isAnim0)
    {
        if (millis() - this->timerCircle0 > 1000)
        {
            this->timerCircle0 = millis();
            this->isPopping = !this->isPopping;
            this->poppingCircle(this->isPopping);
        }
        this->circle->update();
    }
    else {
        float coef_ = (millis() - this->timerAnim0) / 800.;
        this->drawHorizontals(coef_);
    }
}

void DancingHorizontals::poppingCircle(bool isComing_)
{
    int radius_ = 500; // mm
    if (isComing_)
    {
        this->circle->setColor(BLUE);
        this->circle->scaleTo(0, 500);
    }
    else
    {
        this->circle->setColor(RED);
        this->circle->scaleTo(3.0, 2000);
    }
}

void DancingHorizontals::drawHorizontals(float coef_)
{
    int minWidth_ = - coef_ * ledScreen.cols / 3; // px
    int maxWidth_ = coef_ * ledScreen.cols;
    float dRow_ = 60; // ms
    for (int i = 0; i < ledScreen.rows; i++)
    {
        float speed_ = abs(cos(2 * PI * (millis() - i * dRow_) / 5000.));
        ledScreen.hLine(i, 0, maxWidth_ * speed_ + minWidth_, BLUE);

        speed_ = abs(cos(PI / 2. + 2 * PI * (millis() - i * dRow_) / 5000.));
        ledScreen.hLine(i, ledScreen.cols - (maxWidth_ * speed_ + minWidth_), ledScreen.cols, RED);
    }
}

#endif