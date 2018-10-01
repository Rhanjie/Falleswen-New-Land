#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"
#include "Icon.h"

class Map;
class Hud : public sf::Drawable {
public:
    void init(Map& map, sf::Vector2u windowSize);
    void update(Map& map, sf::Vector2f mousePosition);

    bool interact(Map& map, sf::Vector2f mousePosition);

    void setTargetInfo(const std::string &name);
    Minimap &getMinimap();

private:
    sf::Font font;
    sf::Text targetName;
    sf::Text debugLabel;

    sf::Sprite leftPanel, centerPanel, rightPanel;
    std::vector<Icon*> iconsPanel;

    sf::Vector2u windowSize;

    Minimap minimap;

    void createLeftPanel();
    void createRightPanel();
    void createIconPanel();

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif //IZOGAME_HUD_H
