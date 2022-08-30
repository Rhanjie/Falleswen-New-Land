#ifndef FALLESWEN_BASICPLAYERINTERACTION_H
#define FALLESWEN_BASICPLAYERINTERACTION_H

#include <SFML/Graphics.hpp>
#include <cmath>

enum BrushType
{
    BrushType_Singular,
    BrushType_Line,
    BrushType_Linear,
    BrushType_Rectangular,
    BrushType_Circural,
};

enum BrushOperation
{
    BrushOp_None,
    BrushOp_Render,
    BrushOp_Place,
    BrushOp_Remove,
    BrushOp_Flatten,
};

enum BrushRepeatMode
{
    BrushRepeatMode_Single,
    BrushRepeatMode_Continuous,
};

class Map;
class MapObject;
class PlayerData;
class BasicPlayerInteraction {
public:
    explicit BasicPlayerInteraction(PlayerData* owner, Map* map);

    virtual bool selectTileAndObject(sf::Vector2i tilePosition);
    virtual void selectTileAndObjectUnderMouse(sf::Vector2f mousePosition);
    virtual void setChosenObject(const std::string& id);

    virtual bool interact();

    std::string getChosenID();

    bool canBuild = false;

protected:
    std::string chosenId = "";

    Map* map;

    int moneyCost = 0;
    int woodCost = 0;
    int stoneCost = 0;
    int32_t hasWorker = 0;

    void setNeighboringTiles(sf::Vector2f position);
    void updateRequiredResourcesToBuild();
    bool checkRequiredResources();
    void takeRequiredResources();

    bool buildObject();
    bool removeSelectedObject();

private:
    PlayerData* owner;
};

#endif //FALLESWEN_BASICPLAYERINTERACTION_H
