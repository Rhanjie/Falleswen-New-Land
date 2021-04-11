#ifndef FALLESWEN_EDITOR_H
#define FALLESWEN_EDITOR_H

#include "Stage.h"
#include "../userInterface/UserInterface.h"
#include "../EventSystem/ScenarioMode.h"
#include "../maps/Map.h"
#include "../players/Player.h"
#include "StageGameplay.h"

class Editor : public Stage
{
public:
	explicit Editor(sf::RenderWindow *window);
	void start() override;
	void exit() override;
	void pollEvent(GameManager& gameManager) override;
	void serve(GameManager& gameManager) override;

	void HostScenarioEditor(int32_t *execute);

	sf::RenderWindow* Window;
	sf::Font Font;
	CustomScenario Scenario;
	Player Players;
	Map GameMap;
	Camera Cam;
	Interface::UserInterface UserInterface;

    std::vector<MenuItem> map_objects;
};

#endif //FALLESWEN_EDITOR_H