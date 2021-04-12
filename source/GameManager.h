#ifndef FALLESWEN_GAMEMANAGER_H
#define FALLESWEN_GAMEMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "utilities/Logger.h"
#include "utilities/graphics/ResourceManager.h"
#include "stages/Stage.h"

#include "stages/StageMenu.h"
#include "stages/StageGameplay.h"
#include "stages/Editor.h"

//TODO: How can I remove this declaration?
class Stage;

class GameManager {
    friend Stage;

public:
    GameManager(unsigned int w, unsigned int h, const std::string& title);

    void runGame();
    void setStage(Stage* newStage);
    inline Stage* getStage();
	
	void switchToMenu();
	void switchToGameplay(GameplayOptions &options, const CustomScenario *scenario_to_copy = 0);
    void switchToGameplayFromEditor(const CustomScenario* scenario_to_copy = 0);
    void switchToEditor();
protected:
    sf::RenderWindow window;
    sf::ContextSettings settings;

private:
    Editor editor;
	StageMenu menu;
	StageGameplay gameplay;
	Stage *stage            = nullptr;
};

#endif //FALLESWEN_GAMEMANAGER_H