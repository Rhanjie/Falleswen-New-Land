#ifndef IZOGAME_ANIMATION_H
#define IZOGAME_ANIMATION_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Logger.h"
#include "ExTexture.h"

class Animation {
public:
    Animation(const ExTexture &_texture, sf::Sprite *_sprite, sf::Time _frameTime);

    const ExTexture &texture;
    sf::Sprite *sprite;

    int currentAnim = 0;
    int currentFrame = 0;

    sf::Time frameTime;
    sf::Clock frameClock;

    std::map<std::string, int> types;

    void play();

    //TODO: Not tested yet
    void setAnimation(std::string id);

private:

    void setNextFrame();
};

#endif //IZOGAME_ANIMATION_H
