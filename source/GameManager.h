#ifndef IZOGAME_GAMEMANAGER_H
#define IZOGAME_GAMEMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "utilities/Logger.h"
#include "utilities/ResourceManager.h"
#include "Stage.h"

//TODO: How can I remove this declaration?
class Stage;

class GameManager {
    friend Stage;

public:
    GameManager(unsigned int w, unsigned int h, const std::string& title);

    void runGame();
    void setStage(Stage* newStage);

    Stage* stage;

protected:
    sf::RenderWindow window;
};

#endif //IZOGAME_GAMEMANAGER_H
