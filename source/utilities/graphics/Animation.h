#ifndef IZOGAME_ANIMATION_H
#define IZOGAME_ANIMATION_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "../Logger.h"
#include "ExTexture.h"

struct AnimationData {
    int row = 1;
    int col = 1;
};

class Animation {
public:
    Animation(const ExTexture &_texture, sf::Time _frameTime);

    const ExTexture &texture;
    std::vector<sf::Sprite*>sprites;

    std::map<std::string, AnimationData> data;

    void play();

    void set(const std::string& id);
    void add(const std::string& id, int row, int columns);

    void addSprite(sf::Sprite* sprite);

private:
    sf::Time frameTime;
    sf::Clock frameClock;

    std::string currAnimName = "";
    int currentAnim = 0;
    int currentFrame = 0;

    void setNextFrame();
};

#endif //IZOGAME_ANIMATION_H
