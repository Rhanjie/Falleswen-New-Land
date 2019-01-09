#include "Stage.h"

Stage::Stage(sf::RenderWindow* window) {
    this->window = window;
    normalView = window->getDefaultView();
}