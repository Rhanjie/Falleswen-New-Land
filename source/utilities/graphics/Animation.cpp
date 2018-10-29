#include "Animation.h"

Animation::Animation(const ExTexture &_texture, int columns, sf::Time _frameTime)
        : texture(_texture)
        , frameTime(_frameTime){

    this->add("idle", 0, columns, frameTime); //texture.getColumns()
    this->set("idle");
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

    int i = 0;
    for(auto sprite : sprites)
        sprite->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}

void Animation::add(const std::string& id, int row, int columns, sf::Time frameTime) {
    data[id].row = row;
    data[id].col = columns;
    data[id].frameTime = frameTime;
}

void Animation::addSprite(sf::Sprite* sprite) {
    sprites.push_back(sprite);

    unsigned int w = texture.getWFrame();
    unsigned int h = texture.getHFrame();

    (*(sprites.end() - 1))->setTextureRect(sf::IntRect(currentFrame * w, currentAnim * h, w, h));
}
