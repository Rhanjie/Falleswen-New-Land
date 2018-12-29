#ifndef IZOGAME_GAMEMANAGER_H
#define IZOGAME_GAMEMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "utilities/Logger.h"
#include "utilities/graphics/ResourceManager.h"
#include "stages/Stage.h"

//TODO: How can I remove this declaration?
class Stage;

class GameManager {
    friend Stage;

public:
    GameManager(unsigned int w, unsigned int h, const std::string& title);

    void runGame();
    void setStage(Stage* newStage);
    inline Stage* getStage();

	//Stage *game, *menu;
protected:
    sf::RenderWindow window;
    sf::ContextSettings settings;

private:
    Stage* stage;
};

#endif //IZOGAME_GAMEMANAGER_H