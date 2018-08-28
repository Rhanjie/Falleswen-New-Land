#ifndef IZOGAME_MAPINTERACTION_H
#define IZOGAME_MAPINTERACTION_H

#include <SFML/Graphics.hpp>

class Map;
class MapInteraction {
private:
    std::string chosenId = "";

    //MapTile* tile = nullptr;
    //MapPlant* object = nullptr;

    Map* map;

    sf::Sprite chosenObject = sf::Sprite();
    sf::Color normalColor, normalObjectColor;

public:
    explicit MapInteraction(Map* map);

    void selectTileAndObject(Map* map, sf::Vector2f position);
    void buildTile();
    void buildObject(sf::Vector2f position);

    void setChosenObject(const std::string& id);
    void setNormalColor(sf::Color newColor);
    void setNormalObjectColor(sf::Color newColor);

    std::string getChosenID();
    sf::Sprite &getChosenObject();
    sf::Color getNormalColor();
    sf::Color getNormalObjectColor();

    bool canBuild = false;

};

#endif //IZOGAME_MAPINTERACTION_H
