#ifndef FALLESWEN_EXSOUND_H
#define FALLESWEN_EXSOUND_H

#include <SFML/Audio.hpp>


class ExSound: public sf::Sound {
public:
    void init(float delay);
    void update();

    float getDelay() const;
    bool isFinished() const;

    static void registerForLua();

private:
    float delay = 0.0f;
    float timer = 0.0f;

    bool finished = false;
};

#endif //FALLESWEN_EXSOUND_H
