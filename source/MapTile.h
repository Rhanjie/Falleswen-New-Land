#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>

class MapTile {
private:
    std::string id = "";
    int posX = 0, posY = 0;
    sf::Sprite sprite;

public:
    MapTile(const std::string &id, const sf::Texture &texture, int posX, int posY, int colorBase[3], int colorVar[3]);

    std::string getId() const;
    void setId(const std::string &id);

    sf::Sprite &getSprite();
    void setSprite(const sf::Texture &texture);

    void setPosition(int x, int y);

    void render(sf::RenderWindow &window);
};


#endif //IZOGAME_MAPTILE_H
