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
    void init(Map& map, sf::Vector2u windowSize);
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

    Minimap minimap;
    MapBuilding* target = nullptr;

	std::string name, desc;

	struct Windows
	{
		UIWindow *toolbar, *map, *weather, *selection, *build;
	} windows;

	struct ResourcesInfo
	{
		uint32_t wood, stone, money, people;
	};

	ResourcesInfo resourcesInfo;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    void Toolbar(void);
    void Selection(void);
    void BuildMenu(Map &map);
    void WeatherInfo(void);
    void Minimap(void);
};

#endif //IZOGAME_HUD_H
