#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"
#include "../../maps/objects/buildings/MapBuilding.h"

class Map;
class Hud : public sf::Drawable {
public:
    void init(Map& map, sf::Vector2u windowSize);
    void update(Map& map, sf::Vector2f mousePosition);
    void updateSize(sf::Vector2u windowSize);

    bool interact(Map& map, sf::Vector2f mousePosition);
    void unlockBuildings();

    void setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building = nullptr);
    void setStatement(const std::string &message);

    Minimap &getMinimap();

private:
    sf::Font font;
    sf::Text targetName;
    sf::Text targetDesc;
    sf::Text statement;

    sf::Sprite leftPanel, centerPanel, rightPanel;
    std::vector<Icon*> iconsPanel;
    sf::Sprite resMoney, resWood, resStone;

    sf::Vector2u windowSize;

    Minimap minimap;
    MapBuilding* target = nullptr;

    void createLeftPanel();
    void createRightPanel();
    void createIconPanel(bool clear);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif //IZOGAME_HUD_H
