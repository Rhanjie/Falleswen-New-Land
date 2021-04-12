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
	CustomScenario scenario;

    std::vector<MapObjectMetadata> mapObjects;

private:
	sf::Event event;
	sf::View normalView;

	sf::Vector2f fixedMousePosition;
	sf::Vector2f windowMousePosition;
	sf::Vector2i centerTilePosition;

	void resetGameState();
	void hostScenarioEditor(int32_t* execute);
};

#endif //FALLESWEN_EDITOR_H