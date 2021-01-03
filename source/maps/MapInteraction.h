#ifndef FALLESWEN_MAPINTERACTION_H
#define FALLESWEN_MAPINTERACTION_H

#include <SFML/Graphics.hpp>
#include <cmath>

class Map;
class MapObject;
class Player;
class Hud;
class MapInteraction {
public:
    explicit MapInteraction(Player* player, Map* map, Hud* hud);

    void selectTileAndObject(sf::Vector2f position);
    void setChosenObject(const std::string& id);

    void interact();

    void setSelectionMode(bool isSet);
    bool isSelectionMode() const;
    bool isMouseMoved() const;

    void setStartMousePosition(sf::Vector2f position);
    void setSecondMousePosition(sf::Vector2f position);

    sf::FloatRect getRect();
    void updateSelectionRect();
    void renderSelectionRect(sf::RenderTarget& target) const;

    std::string getChosenID();
    sf::Sprite getChosenSprite() const;

    bool canBuild = false;

private:
    std::string chosenId = "";
    sf::Sprite chosenSprite = sf::Sprite();

    Player* player;
    Map* map;
    Hud* hud;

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
    bool checkRequiredResources(bool canTakeIt = false);

    void buildObject();
    void removeSelectedObject();
    void setObjectInfo();
};

#endif //FALLESWEN_MAPINTERACTION_H
