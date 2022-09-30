#ifndef FALLESWEN_STAGEGAMEPLAY_H
#define FALLESWEN_STAGEGAMEPLAY_H

#include "sol.hpp"

#include "Stage.h"
#include "StageMenu.h"
#include "../utilities/Camera.h"
#include "../maps/Map.h"
#include "../players/Player.h"
#include "../gui/hud/Hud.h"
#include "../players/EnemyPlayer.h"
#include "../systems/SeasonsManager.h"
#include "../systems/MouseInput.h"
#include "../systems/MapCursor.h"

struct GameplayOptions{
    Map::Size mapSize;
    Map::Type terrainType;
    Map::ResourcesNum resourcesNum;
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

    void Load(const char* path);
    void Save(const char* path);
private:
    MouseInput mouseInput;
	Camera camera;
    Player player;
    Map map;
    Hud hud;
    MapCursor cursor;

    std::vector<EnemyPlayer> enemies;

    sf::View normalView;

    sf::Vector2f fixedMousePosition;
    sf::Vector2f windowMousePosition;
    sf::Vector2i centerTilePosition;

    sf::Sound sound;

    void update(GameManager &gameManager);
    void render();

	void DrawDebugCameraBounds();
	void updateCamera();
    bool updatePauseMenu(GameManager &gameManager);

    void HandleMouseButtonEvent(const sf::Event &event);

	struct {
        Camera camera;

		bool enableDebugCamera = false;
		bool culling = true;
	} debug;
};

#endif //FALLESWEN_STAGEGAMEPLAY_H
