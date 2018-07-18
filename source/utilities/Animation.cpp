#include "Animation.h"

Animation::Animation(const ExTexture &_texture, sf::Sprite *_sprite, sf::Time _frameTime)
        : texture(_texture)
        , sprite(_sprite)
        , frameTime(_frameTime){

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::play() {
    if(frameClock.getElapsedTime() >= frameTime) {
        this->setNextFrame();

        frameClock.restart();
    }
}

void Animation::setAnimation(std::string id) {
    if (types.find(id) != types.end())
        currentAnim = types[id];
}

void Animation::setNextFrame() {
    currentFrame += 1;

    if (currentFrame > texture.getColumns() - 1)
        currentFrame = 0;

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}