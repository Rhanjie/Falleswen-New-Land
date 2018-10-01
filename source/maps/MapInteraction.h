#ifndef IZOGAME_MAPINTERACTION_H
#define IZOGAME_MAPINTERACTION_H

#include <SFML/Graphics.hpp>


class Map;
class MapPlant;
class PlayerData;
class MapInteraction {
public:
    explicit MapInteraction(Map* map);

    void selectTileAndObject(Map* map, sf::Vector2f position);
    void setChosenObject(const std::string& id);
    MapPlant* buildObject(PlayerData& owner);

    std::string getChosenID();
    sf::Sprite &getChosenObject();

    bool canBuild = false;

private:
    std::string chosenId = "";
    sf::Sprite chosenObject = sf::Sprite();

    Map* map;

    void setNeighboringTiles(sf::Vector2f position);

};

#endif //IZOGAME_MAPINTERACTION_H
