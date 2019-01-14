#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"
#include "../../utilities/Node.h"
#include "../../utilities/graphics/Animation.h"

class MapObject;
class MapTile : public MapRenderedObject {
public:
    enum State {NotCollision, Collision};

    MapTile(const std::string &type, const ExTexture &texture, sf::Vector2f position,
            int colorBase[3], int colorVar[3], bool synchronized, int height = 0);
    ~MapTile();

    MapTile(const MapTile &mapTile);

    void update() override;

    std::string getObjectIdOnTile();
    void setObjectIdOnTile(const std::string &objectId);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);
    Animation* getAnimation();

    //TODO: Pathfinding
    //void setNodeState(Node::State newState);
    //void setState(State newState);
    //State& getState();
    //Node* getNode();
    //void setParent(MapTile* newParent);
    //MapTile* getParent();

protected:
    //Node node;
    //MapTile* parent = nullptr;

    bool synchronized = false;

    std::string objectId;

    State state = State::NotCollision;
    Animation* animation = nullptr;

    bool buildBlock = false;
    int height = 0;

    void loadLuaValues(const ExTexture &texture) override;
};

#endif //IZOGAME_MAPTILE_H
