#ifndef IZOGAME_STAGEGAMEPLAY_H
#define IZOGAME_STAGEGAMEPLAY_H

#include "Stage.h"
#include "StageMenu.h"
#include "../utilities/Camera.h"
#include "../maps/Map.h"
#include "../players/Player.h"
#include "../gui/hud/Hud.h"
#include "sol.hpp"

#include "../GameManager.h"

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window, const std::string& mapSize,
            const std::string& terrainType, const std::string& numOfResources);

	void start() override;
	void exit() override;
    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;
	void resetGameState();
private:
    Hud hud;
    Map map;

    Camera camera;
    Player player;

    sf::Vector2f fixedMousePosition;
    sf::Vector2f windowMousePosition;
    sf::Vector2i centerTilePosition;
};

#endif //IZOGAME_STAGEGAMEPLAY_H
