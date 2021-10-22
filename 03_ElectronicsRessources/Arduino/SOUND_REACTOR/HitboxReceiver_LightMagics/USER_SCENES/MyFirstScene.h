#ifndef _MY_FIRST_SCENE
#define _MY_FIRST_SCENE

#include "../_SCENE/Scene.h"
#include "../USER_ANIMATIONS/BarMovingHorizontal.h"

class MyFirstScene : public Scene
{
private:
    BarMovingHorizontal barMovHztl;
public:
    MyFirstScene();
    ~MyFirstScene();

    void setNote(byte channel_, byte note_, byte velocity_);
    void update();
};

MyFirstScene::MyFirstScene() : Scene(), barMovHztl()
{
    Serial.println("Constructor MyFirstScene");
}

MyFirstScene::~MyFirstScene()
{
    Serial.println("Destructor MyFirstScene");
}

void MyFirstScene::setNote(byte channel_, byte note_, byte velocity_) {
    switch(channel_) {
        case 1:
            this->barMovHztl.setIntensity(velocity_/127.0); // test
            this->barMovHztl.setRate(this->tempoMs / 1000.); // test
            this->barMovHztl.trigAnimation();
        default:
            break;
    }
}

void MyFirstScene::update() {
    this->barMovHztl.update();
}

#endif