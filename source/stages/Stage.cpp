#include "Stage.h"

Stage::Stage(sf::RenderWindow* window) {
    this->window = window;
}

void Stage::start(bool forceReset) {
    if (forceReset) {
        this->resetGameState();
    }
}

void Stage::DispatchEvent(sf::Event Event)
{
    switch (Event.type)
    {
        case sf::Event::Closed:
        {
            SoundManager::clearAll();
            window->close();
        } break;

        case sf::Event::LostFocus:
        {
            isActive = false;
        } break;

        case sf::Event::GainedFocus:
        {
            isActive = false;
        } break;
    }
}