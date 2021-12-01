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
	Camera camera;
    Player player;
    Map map;
    Hud hud;

    std::vector<EnemyPlayer> enemies;

    sf::View normalView;

    sf::Vector2f fixedMousePosition;
    sf::Vector2f windowMousePosition;
    sf::Vector2i centerTilePosition;

    sf::Sound sound;

    void updateSection(GameManager &gameManager);
    void renderSection();

	void drawCameraRegion();
	void updateCamera();
    bool updatePauseMenu(GameManager &gameManager);

    void HandleMouseButtonEvent(const sf::Event &event);
    void HandleDrag(const sf::Event &event);
    int32_t IsDragging = 0;
    int32_t DragStart = 0;
    int32_t DragEnd = 0;
    int32_t DragEnded = 0;
    sf::Vector2f DragStartCursorPos;

	struct {
        Camera camera;

		bool enableDebugCamera = false;
		bool culling = true;
	} debug;
};

#endif //FALLESWEN_STAGEGAMEPLAY_H
