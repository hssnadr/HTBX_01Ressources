#ifndef _MY_FIRST_SCENE
#define _MY_FIRST_SCENE

#include "../_SCENE/Scene.h"
#include "../USER_ANIMATIONS/BarMovingUp.h"
#include "../USER_ANIMATIONS/BarMovingLeft.h"
#include "../USER_ANIMATIONS/Sparkles.h"

class MyFirstScene : public Scene
{
private:
    BarMovingUp barUp;
    BarMovingLeft barLeft;
    Sparkles sparkles;

public:
    MyFirstScene();
    ~MyFirstScene();

    void noteIn(byte channel_, byte note_, byte velocity_);
    void noteOut(byte channel_, byte note_);
    void update();
};

MyFirstScene::MyFirstScene() : Scene(), barUp(), barLeft(), sparkles()
{
    Serial.println("Constructor MyFirstScene");
}

MyFirstScene::~MyFirstScene()
{
    Serial.println("Destructor MyFirstScene");
}

void MyFirstScene::noteIn(byte channel_, byte note_, byte velocity_)
{
    switch (channel_)
    {
    case 1:
        if (note_ == 36)
        {
            this->barUp.setIntensity(velocity_ / 127.0); // test
            this->barUp.setRate(this->tempoMs / 1000.);  // test
            this->barUp.trigIn();
        }

        if (note_ == 38)
        {
            this->barLeft.trigIn();
        }
        break;

    case 2:
        this->sparkles.setIntensity(velocity_ / 127.0);
        this->sparkles.trigIn();
        break;

    default:
        break;
    }
}

void MyFirstScene::noteOut(byte channel_, byte note_)
{
    switch (channel_)
    {
    case 2:
        this->sparkles.trigOut();
        break;

    default:
        break;
    }
}

void MyFirstScene::update()
{
    this->sparkles.update();
    this->barUp.update();
    this->barLeft.update();
}

#endif