#ifndef FALLESWEN_BASICPLAYERINTERACTION_H
#define FALLESWEN_BASICPLAYERINTERACTION_H

#include <SFML/Graphics.hpp>
#include <cmath>

class Map;
class MapObject;
class PlayerData;
class BasicPlayerInteraction {
public:
    explicit BasicPlayerInteraction(PlayerData* owner, Map* map);

    virtual void selectTileAndObject(sf::Vector2f position);
    virtual void setChosenObject(const std::string& id);

    virtual void interact();

    std::string getChosenID();

    bool canBuild = false;

protected:
    std::string chosenId = "";

    Map* map;

    int moneyCost = 0;
    int woodCost = 0;
    int stoneCost = 0;

    void setNeighboringTiles(sf::Vector2f position);
    void updateRequiredResourcesToBuild();
    bool checkRequiredResources();
    void takeRequiredResources();

    void buildObject();
    void removeSelectedObject();

private:
    PlayerData* owner;
};

#endif //FALLESWEN_BASICPLAYERINTERACTION_H
