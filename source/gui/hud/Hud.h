#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics.hpp>
#include "Minimap.h"

class Icon : public sf::Sprite {
public:
    Icon(const std::string& buildingId, sf::Texture& texture, sf::Vector2f position, sf::Vector2f size);

    void setAlpha(int alpha);

    std::string getBuildingId();
private:
    std::string buildingId = "";

};

class Map;
class Hud : public sf::Drawable {
public:
    void init(Map& map, sf::Vector2u windowSize);
    void update(Map& map, sf::Vector2f mousePosition);

    void changeDescription(const std::string& text);
    Minimap &getMinimap();

private:
    sf::Font font;
    sf::Text targetDesc;

    sf::Texture backgroundTexture;
    sf::RectangleShape background;

    std::vector<Icon*>panelIcons;
    sf::Texture texture;

    sf::Vector2u windowSize;

    Minimap minimap;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;

};

#endif //IZOGAME_HUD_H
