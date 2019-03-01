#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"
#include "../../maps/objects/buildings/MapBuilding.h"

#include "../Gui.h"

class Map;
class Hud : public sf::Drawable {
public:
    enum MenuButtonStatus {SAVE, LOAD, MAIN_MENU, EXIT, NONE};

    void init(Map& map, sf::Vector2u windowSize, PlayerData &playerData);
    void update(Map& map, sf::Vector2f mousePosition);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);

    bool interact(Map& map, sf::Vector2f mousePosition);
    void unlockBuildings();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);
    MenuButtonStatus getMenuButtonStatus();

    void showOrHidePauseMenu();

    Minimap &getMinimap();

private:
    sf::Vector2u windowSize;
    std::string name, desc;

    Minimap minimap;
    PlayerData *playerData = nullptr;
    MapBuilding* target = nullptr;

	struct Windows {
        UIWindow *toolbar, *map, *weather, *selection, *build, *pause_menu, *research, *log;
	} windows;

    MenuButtonStatus menuButtonStatus = NONE;

    sf::Vector2f resourceBarPosition = sf::Vector2f(58.0f, 35.0f);
    sf::Vector2f buildingGridPosition = sf::Vector2f(0.0f, 60.0f);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    void toolbar();
    void selection();
    void buildMenu(Map &map);
    void weatherInfo();
    void minimapPanel();
    void pauseMenu();
    void researchMenu();
    void messageLog();
};

#endif //IZOGAME_HUD_H
