#ifndef IZOGAME_MAPINTERACTION_H
#define IZOGAME_MAPINTERACTION_H

#include <SFML/Graphics.hpp>

class Map;
class MapInteraction {
private:
    std::string chosenId = "";

    Map* map;

    sf::Sprite chosenObject = sf::Sprite();

    void setNeighboringTiles(sf::Vector2f position);

public:
    explicit MapInteraction(Map* map);

    void selectTileAndObject(Map* map, sf::Vector2f position);
    void buildTile();
    void buildObject(sf::Vector2f position);

    void setChosenObject(const std::string& id);

    std::string getChosenID();
    sf::Sprite &getChosenObject();

    bool canBuild = false;

};

#endif //IZOGAME_MAPINTERACTION_H
