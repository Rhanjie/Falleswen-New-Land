#ifndef IZOGAME_STAGEGAMEPLAY_H
#define IZOGAME_STAGEGAMEPLAY_H

#include "Stage.h"
#include "StageMenu.h"
#include "../utilities/Camera.h"
#include "../maps/Map.h"
#include "../players/Player.h"
#include "../gui/hud/Hud.h"
#include "sol.hpp"

struct GameplayOptions{
    std::string mapSize;
    std::string terrainType;
    std::string numOfResources;
};

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window);

	void start() override;
	void exit() override;
    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;
	void resetGameState();

	void setMapSettings(GameplayOptions &gameplayOptions);

private:
    Hud hud;
	Camera camera;
    Player player;
    Map map;

    sf::View normalView;

    sf::Vector2f fixedMousePosition;
    sf::Vector2f windowMousePosition;
    sf::Vector2i centerTilePosition;

	void DrawEditor();
	void DrawCameraRegion(void);
	void UpdateCamera(void);

	struct
	{
		bool enableDebugCamera = false;
		bool culling = true;
		Camera camera;
	} debug;
};

#endif //IZOGAME_STAGEGAMEPLAY_H
