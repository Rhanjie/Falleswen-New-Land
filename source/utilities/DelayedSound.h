#ifndef FALLESWEN_DELAYEDSOUND_H
#define FALLESWEN_DELAYEDSOUND_H

#include <SFML/Audio.hpp>
#include "graphics/ResourceManager.h"
#include "sol.hpp"
#include "DeltaTime.h"

class DelayedSound: public sf::Sound {
public:
    void init(float delay);

    float getDelay() const;

    static void registerForLua();

private:
    float delay = 0.0f;

    float timer = 0.0f;
};


#endif //FALLESWEN_DELAYEDSOUND_H
