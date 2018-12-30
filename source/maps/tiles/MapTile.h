#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"
#include "../../utilities/Node.h"

class MapPlant;
class MapTile : public MapRenderedObject {
public:
    enum State {NotCollision, Collision};

    MapTile(const std::string &id, const ExTexture &texture, sf::Vector2f position,
            int colorBase[3], int colorVar[3], int height = 0);

    void update() override;

    MapPlant* getObjectOnTile();
    void setObjectOnTile(MapPlant* object);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);

    void setNodeState(Node::State newState);
    void setState(State newState);
    State& getState();
    Node* getNode();

    void setParent(MapTile* newParent);
    MapTile* getParent();

protected:
    Node node;
    MapPlant* object = nullptr;
    MapTile* parent = nullptr;

    State state = State::NotCollision;

    bool buildBlock = false;
    int height = 0;

    void loadLuaValues(const ExTexture &texture) override;
};

#endif //IZOGAME_MAPTILE_H
