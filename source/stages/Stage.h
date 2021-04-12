#ifndef FALLESWEN_STAGE_H
#define FALLESWEN_STAGE_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../utilities/Logger.h"
#include "../utilities/graphics/ResourceManager.h"

//TODO: How can I remove this declaration?
class GameManager;

class Stage {
public:
	virtual void start(bool forceReset = true);
	virtual void exit() = 0;
    virtual void pollEvent(GameManager &gameManager) = 0;
    virtual void serve(GameManager &gameManager) = 0;
protected:
    virtual void resetGameState() = 0;
    void DispatchEvent(sf::Event Event);

    sf::RenderWindow* window;
    sf::Event event;

    bool isActive = true;

    explicit Stage(sf::RenderWindow* window);
};

#endif //FALLESWEN_STAGE_H
