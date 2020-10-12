#ifndef FALLESWEN_ANIMATION_H
#define FALLESWEN_ANIMATION_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include "ResourceManager.h"
#include "../Logger.h"
#include "ExTexture.h"

struct AnimationData {
    int row = 1;
    int col = 1;

    sf::Time frameTime = sf::seconds(1);

    std::string soundId = "";
    float secondsDelay = 0.0f;
};

class Animation {
public:
    Animation(const ExTexture &texture);

    const ExTexture &texture;
    std::vector<sf::Sprite*>sprites;
    //std::vector<std::shared_ptr<sf::Sprite>>sprites;

    std::map<std::string, AnimationData> data;

    void play();

    void set(const std::string& id);
    void add(const std::string& id, int row, int columns, sf::Time seconds, std::string soundId, float secondsDelay);
    void addSprite(sf::Sprite* sprite);
    void removeSprite(sf::Sprite* deleteSprite);

    void loadAnimationsFromLua(const std::string& id);

    std::string getCurrAnimName();

private:
    sf::Time frameTime;
    sf::Clock frameClock;

    std::string currAnimName = "";
    int currentAnim = 0;
    int currentFrame = 0;

    void setNextFrame();
    void playSound();
};

#endif //FALLESWEN_ANIMATION_H
