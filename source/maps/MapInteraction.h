#ifndef IZOGAME_MAPINTERACTION_H
#define IZOGAME_MAPINTERACTION_H

#include <SFML/Graphics.hpp>

class Map;
class MapInteraction {
private:

public:
    std::string chosenID = "";

    //MapTile* tile = nullptr;
    //MapPlant* object = nullptr;
    sf::Sprite chosenObject = sf::Sprite();

    sf::Color normalColor, normalObjectColor;

    void selectTileAndObject(Map* map, sf::Vector2f position);
    void setChosenObject(const std::string& id);

};

#endif //IZOGAME_MAPINTERACTION_H
