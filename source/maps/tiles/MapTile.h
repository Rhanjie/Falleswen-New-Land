#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"
#include "../../utilities/Node.h"
#include "../../utilities/graphics/Animation.h"

class MapObject;
class MapTile : public MapRenderedObject {
public:
    enum State {NotCollision, Collision};

    MapTile(const std::string &type, const ExTexture &texture, sf::Vector2f position, Map* mapHandle,
            int colorBase[3], int colorVar[3], bool synchronized, int height = 0);
    MapTile(const MapTile &mapTile);
    ~MapTile() override;

    static void registerForLua();

    void update() override;

    //std::string getObjectIdOnTile();
    MapObject *getObjectOnTile();
    //void setObjectIdOnTile(const std::string &objectId);
    void setObjectOnTile(MapObject *object);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);
    Animation* getAnimation();

    void setDefaultColor();

    void addNewPathfind(const std::string &id);
    void setNodeState(const std::string &id, Node::State newState);
    void setState(State newState);
    State getState();
    Node* getNode(const std::string &id);

    void setParent(const std::string &id, MapTile* newParent);
    MapTile* getParent(const std::string &id);

protected:
    std::map<std::string, Node>nodes;
    std::map<std::string, MapTile*>parents;

    std::string objectId;
    MapObject* object = nullptr;

    State state = State::NotCollision;
    Animation* animation = nullptr;
    sf::Color defaultColor;

    bool synchronized = false;
    bool buildBlock = false;
    int height = 0;

    void loadLuaValues(const ExTexture &texture) override;
};

#endif //IZOGAME_MAPTILE_H
