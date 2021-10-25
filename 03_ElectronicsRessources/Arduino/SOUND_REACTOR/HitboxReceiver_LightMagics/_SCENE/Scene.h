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

    void noteIn(byte channel_, byte note_, byte velocity_);
    void noteOut(byte channel_, byte note_);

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

void Scene::noteIn(byte channel_, byte note_, byte velocity_) {
    // Define by children class
    Serial.println("Scene::noteIn(byte channel_, byte note_, byte velocity_) undefined");
}

void Scene::noteOut(byte channel_, byte note_) {
    // Define by children class
    Serial.println("Scene::noteOut(byte channel_, byte note_) undefined");
}

void Scene::update() {
    // Serial.println("Scene update");
}

#endif