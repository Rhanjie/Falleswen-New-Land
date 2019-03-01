#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"
#include "../../maps/objects/buildings/MapBuilding.h"

#include "../gui.h"

class Map;
class Hud : public sf::Drawable {
public:
    void init(Map& map, sf::Vector2u windowSize, PlayerData &playerData);
    void update(Map& map, sf::Vector2f mousePosition);
    void updateSize(sf::Vector2u windowSize);
	void processEvent(const sf::Event &event);

    bool interact(Map& map, sf::Vector2f mousePosition);
    void unlockBuildings();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);

    Minimap &getMinimap();

private:
    sf::Vector2u windowSize;

    PlayerData *playerData = nullptr;

    Minimap minimap;
    MapBuilding* target = nullptr;

	std::string name, desc;

	struct Windows
	{
        UIWindow *toolbar, *map, *weather, *selection, *build, *pause_menu, *research, *log;
	} windows;

    sf::Vector2f resourceBarPosition = sf::Vector2f(58.0f, 35.0f);
    sf::Vector2f buildingGridPosition = sf::Vector2f(0.0f, 60.0f);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    void Toolbar(void);
    void Selection(void);
    void BuildMenu(Map &map);
    void WeatherInfo(void);
    void MinimapPanel(void);
    void PauseMenu(void);
    void ResearchMenu(void);
    void MessageLog(void);
};

#endif //IZOGAME_HUD_H
