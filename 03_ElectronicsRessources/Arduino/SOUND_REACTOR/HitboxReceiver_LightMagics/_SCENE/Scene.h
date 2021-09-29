#ifndef _SCENE_
#define _SCENE_

#include "../_SEQUENCER/Sequence.h"

class Scene
{
protected:
    int tempoMs = 500; // init at 120bpm
public:
    Scene();
    ~Scene();

    void setTempoMs(int tempoMs_)
    {
        this->tempoMs = tempoMs_;
    }
};

Scene::Scene()
{
}

Scene::~Scene()
{
}

#endif