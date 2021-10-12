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
};

MyFirstScene::MyFirstScene() : Scene(), barMovHztl()
{
    Serial.println("Constructor MyFirstScene");
}

MyFirstScene::~MyFirstScene()
{
    Serial.println("Destructor MyFirstScene");
}

#endif