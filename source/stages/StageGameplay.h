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
#include "../EventSystem/ScenarioMode.h"

struct GameplayOptions{
    Map::Size mapSize;
    Map::Type terrainType;
    Map::ResourcesNum resourcesNum;
    int32_t scenario;
};

class StageGameplay: public Stage {
public:
    explicit StageGameplay(sf::RenderWindow* window);

	void start(bool forceReset = true) override;
	void exit() override;
    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;

	void setMapSettings(GameplayOptions &gameplayOptions);

    const CustomScenario* ScenarioToCopy;
private:
	Camera camera;
    Player player;
    Map map;
    Hud hud;

    // scenario stuff
    int32_t ScenarioIndex;
    CustomScenario ScenarioMode;
    void HostCustomScenario();
    int32_t ConditionMet(const ScenarioCondition* condition, const GameplayEvents* game_events);
    void ExecuteAction(const ScenarioAction* action, ScenarioObjective *objective);
    void InitializeScenario(void);
    //

    std::vector<EnemyPlayer> enemies;

    sf::View normalView;

    sf::Vector2f fixedMousePosition;
    sf::Vector2f windowMousePosition;
    sf::Vector2i centerTilePosition;

    sf::Sound sound;

    void resetGameState();
    void updateSection(GameManager &gameManager);
    void renderSection();

	void drawCameraRegion();
	void updateCamera();
    bool updatePauseMenu(GameManager &gameManager);

	struct {
        Camera camera;

		bool enableDebugCamera = false;
		bool culling = true;
	} debug;
};

#endif //FALLESWEN_STAGEGAMEPLAY_H
