#ifndef _SCENE_
#define _SCENE_

// #include "../_SEQUENCER/Sequence.h"

class Scene
{
protected:
    int tempoMs = 500; // init at 120bpm
public:
    Scene();
    ~Scene();

    void setNote(byte channel_, byte note_, byte velocity_);
    void setTempoMs(int tempoMs_)
    {
        Serial.print("Scenete::setTempoMs ");
        Serial.println(tempoMS);
        this->tempoMs = tempoMs_;
    }
    int getTempoMs()
    {
        return this->tempoMs;
    }
    void update();
};

Scene::Scene()
{
    Serial.println("Constructor Scene");
}

Scene::~Scene()
{
    Serial.println("Destructor Scene");
}

void Scene::update() {
    // Serial.println("Scene update");
}

#endif