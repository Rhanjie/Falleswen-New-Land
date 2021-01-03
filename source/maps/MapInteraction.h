#ifndef FALLESWEN_MAPINTERACTION_H
#define FALLESWEN_MAPINTERACTION_H

#include <SFML/Graphics.hpp>
#include <cmath>

class Map;
class MapObject;
class PlayerData;
class MapInteraction {
public:
    explicit MapInteraction(Map* map);

    void selectTileAndObject(sf::Vector2f position);
    void setChosenObject(const std::string& id);
    MapObject* buildObject(PlayerData& owner);

    void setSelectionMode(bool isSet);
    bool isSelectionMode() const;
    bool isMouseMoved() const;

    void setStartMousePosition(sf::Vector2f position);
    void setSecondMousePosition(sf::Vector2f position);

    sf::FloatRect getRect();
    void renderSelectionRect(sf::RenderTarget& target);

    std::string getChosenID();
    sf::Sprite &getChosenObject();

    bool canBuild = false;

private:
    std::string chosenId = "";
    sf::Sprite chosenObject = sf::Sprite();

    Map* map;

    int moneyCost = 0;
    int woodCost = 0;
    int stoneCost = 0;

    sf::RectangleShape selectionShape;

    sf::Vector2f startMousePos;
    sf::Vector2f secondMousePos;

    bool selectionMode = false;
    bool isClicked = false;

    void setNeighboringTiles(sf::Vector2f position);
    void updateRequiredResourcesToBuild();
    bool checkRequiredResources(PlayerData& owner, bool canTakeIt = false);
};

#endif //FALLESWEN_MAPINTERACTION_H
