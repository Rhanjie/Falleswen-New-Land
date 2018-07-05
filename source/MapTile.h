#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>

class MapTile {
private:
    int id = 0, posX = 0, posY = 0;
    sf::Sprite sprite;

public:
    MapTile(int id, const sf::Texture &texture, int posX, int posY);

    int getId() const;
    void setId(int id);

    const sf::Sprite &getSprite() const;
    void setSprite(const sf::Texture &texture);

    void setPosition(int x, int y);

    void render(sf::RenderWindow &window);
};


#endif //IZOGAME_MAPTILE_H
