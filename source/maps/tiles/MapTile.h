#ifndef IZOGAME_MAPTILE_H
#define IZOGAME_MAPTILE_H

#include "../MapRenderedObject.h"
#include "../../utilities/Node.h"
#include "../../utilities/graphics/Animation.h"

class MapObject;
class MapTile {
public:
    enum State {NotCollision, Collision};

    MapTile(const std::string &stype, int index, sf::Vector2f position, Map* mapHandle, sf::Vector2i size, int height = 0);
    ~MapTile();

    MapTile(const MapTile &mapTile);

    MapObject *getObjectOnTile();
    void setObjectOnTile(MapObject *object);

    bool getBuildBlock();

    int getHeight();
    void setHeight(int height);

    void addNewPathfind(const std::string &id);

    void setNodeState(const std::string &id, Node::State newState);
    void setState(State newState);
    State getState();
    Node* getNode(const std::string &id);

    void setParent(const std::string &id, MapTile* newParent);
    MapTile* getParent(const std::string &id);

    int getIndex();
    sf::Vector2f getPosition() const;
    sf::Vector2f getCenterPosition() const;
    sf::Vector2i getSize() const;
    std::string getType();

    bool containsPos(sf::Vector2f pos);

private:
    std::map<std::string, Node>nodes;
    std::map<std::string, MapTile*>parents;

    int index;
    std::string objectId;
    MapObject* object = nullptr;

    State state = State::NotCollision;

    Map* mapHandle = nullptr;
    std::string type = "";
    sf::Vector2f position;

    bool buildBlock = false;
    int height = 0;

    sf::Vector2i size;

    void loadLuaValues();
};

#endif //IZOGAME_MAPTILE_H
