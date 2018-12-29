#ifndef IZOGAME_STAGEMENU_H
#define IZOGAME_STAGEMENU_H

#include "Stage.h"
#include "StageGameplay.h"

class StageMenu: public Stage {
public:
    explicit StageMenu(sf::RenderWindow* window);

	void start(void) override;
	void exit(void) override;
    void pollEvent(GameManager &gameManager) override;
    void serve(GameManager &gameManager) override;
private:
    //...
	sf::Font font;
	sf::Text text;

	// Input
	bool right_pressed;
	bool left_pressed;

	// Map Configuration
	std::string mapSize;
	std::string terrainType;

	int mapSizeSelection;
	int terrainTypeSelection;

	// Animation
	float animation;

	// Layout Group
	float text_y_offset;
	int text_id;
	int selection;
	
	void setMapConfiguration(void);
	int pushMenuElement(sf::String string, int element_selection, int max,
		int characterSize = 64);
	void drawMenu(void);
};

#endif //IZOGAME_STAGEMENU_H
