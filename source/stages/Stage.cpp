#include "Stage.h"

Stage::Stage(sf::RenderWindow* window) {
    this->window = window;
}

void Stage::start(bool forceReset) {
    if (forceReset) {
        this->resetGameState();
    }
}