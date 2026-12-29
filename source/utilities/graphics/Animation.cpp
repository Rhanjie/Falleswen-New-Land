#include "Animation.h"
#include "../SoundManager.h"

Animation::Animation(const ExTexture &texture)
        : texture(texture) {

    sprites.clear();
}

void Animation::play() {
    if (frameClock.getElapsedTime() >= frameTime) {
        this->setNextFrame();

        frameClock.restart();
    }
}

void Animation::set(const std::string& id) {
    if (id != currAnimName) {
        if (data.find(id) != data.end()) {
            currAnimName = id;
            currentAnim = data[id].row;
            currentFrame = 0;
            frameTime = data[id].frameTime;

            this->playSound();
        }
    }
}

void Animation::setNextFrame() {
    currentFrame += 1;

    auto &currentData = data[currAnimName];

    if (currentFrame > data[currAnimName].col - 1) {
        currentFrame = 0;

        this->playSound();
    }

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    for(auto &sprite : sprites)
        sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::add(const std::string& id, int row, int columns, sf::Time seconds, std::string soundId, float secondsDelay) {
    data[id].row = row;
    data[id].col = columns;
    data[id].frameTime = seconds;
    data[id].soundId = soundId;
    data[id].secondsDelay = secondsDelay;
}

void Animation::addSprite(sf::Sprite* sprite) {
    sprites.emplace_back(sprite);

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    sprites.back()->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::loadAnimationsFromLua(const std::string &id) {
    sprites.clear();

    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    if ((*lua)[id] != sol::nil) {
        sol::table data = (*lua)[id];

        if (data["animations"] != sol::nil) {
            sol::table animations = data["animations"];

            for (const auto &rawPair : animations) {
                int index = 1;
                int columns = 1;
                float rawFrameTime = 1;
                std::string sound = "";
                float secondsDelay = 0.0f;

                sol::object rawAnimationName = rawPair.first;
                std::string animationName = rawAnimationName.as<std::string>();

                sol::object rawAnimationValues = rawPair.second;
                sol::table animationValues = rawAnimationValues.as<sol::table>();

                //TODO: Improve that code
                int j = 1;
                for (const auto &values : animationValues) {
                    sol::object rawValue = values.second;

                    switch(j++) {
                        case 1: index           = rawValue.as<int>(); break;
                        case 2: columns         = rawValue.as<int>(); break;
                        case 3: rawFrameTime    = rawValue.as<float>(); break;
                        case 4: sound           = rawValue.as<std::string>(); break;
                        case 5: secondsDelay    = rawValue.as<float>(); break;
                        default: break;
                    }
                }

                this->add(animationName, index, columns, sf::seconds(rawFrameTime), sound, secondsDelay);

                if (currAnimName.empty())
                    this->set(animationName);
            }
        }
    }

    //Set if exist
    this->set("idle");
}

std::string Animation::getCurrAnimName() {
    return currAnimName;
}

void Animation::removeSprite(sf::Sprite *deleteSprite) {
    for (int i = 0; i < sprites.size(); i++) {
        if (sprites[i] == deleteSprite)
            sprites.erase(sprites.begin() + i);
    }
}

void Animation::playSound() {
    auto &currentData = data[currAnimName];

    if (!currentData.soundId.empty() && !sprites.empty()) {
        SoundManager::playSound(
                currentData.soundId, sprites[0]->getPosition(), 18, currentData.secondsDelay
        );
    }
}
