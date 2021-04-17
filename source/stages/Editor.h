#ifndef FALLESWEN_EDITOR_H
#define FALLESWEN_EDITOR_H

#include "Stage.h"
#include "../userInterface/UserInterface.h"
#include "../EventSystem/ScenarioMode.h"
#include "../maps/Map.h"
#include "../players/Player.h"

class Editor : public Stage
{
public:
	explicit Editor(sf::RenderWindow *window);

	void start(bool forceReset = true) override;
	void exit() override;
	void pollEvent(GameManager& gameManager) override;
	void serve(GameManager& gameManager) override;

	sf::RenderWindow* window;
	sf::Font font;

	Player player;
	Camera camera;
	Map map;

	Interface::UserInterface userInterface;
	CustomScenario Scenario;

	static constexpr float RowHeight = 14.0f;
	static constexpr float ScrollbarWidth = 12.0f;
private:
	sf::View WindowView;

	void resetGameState();
	void hostScenarioEditor(int32_t* execute);

	void ResizeViews(sf::Vector2f size);

	// objectives
	// 
	// scenario 
	ScenarioResourceName SelectedResource = ResourceName_Wood;
	int32_t SelectedObjective = 0;
	float ObjectiveListScroll = 0.0f;

	// events
	int32_t EventTab = 0;

	int32_t SelectedEvent = 0;
	float EventListScrollValue = 0.0f;

	int32_t SelectedAction = 0;
	float ActionListScrollValue = 0.0f;

	int32_t SelectedNode = 0;
	int32_t DummyTreeNodeState = 0;
};

#endif //FALLESWEN_EDITOR_H