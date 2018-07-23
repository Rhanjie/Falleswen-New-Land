#include "Animation.h"

Animation::Animation(const ExTexture &_texture, sf::Sprite *_sprite, sf::Time _frameTime)
        : texture(_texture)
        , sprite(_sprite)
        , frameTime(_frameTime){

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    this->add("idle", 0, texture.getColumns());
    this->set("idle");

    sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::play() {
    if(frameClock.getElapsedTime() >= frameTime) {
        this->setNextFrame();

        frameClock.restart();
    }
}

void Animation::set(const std::string& id) {
    if (data.find(id) != data.end()) {
        currAnimName = id;
        currentAnim  = data[id].row;
        currentFrame = 0;
    }
}

void Animation::setNextFrame() {
    currentFrame += 1;

    if (currentFrame > data[currAnimName].col - 1)
        currentFrame = 0;

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::add(const std::string& id, int row, int columns) {
    data[id].row = row;
    data[id].col = columns;
}