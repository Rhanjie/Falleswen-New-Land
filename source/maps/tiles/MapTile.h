#ifndef FALLESWEN_MAPTILE_H
#define FALLESWEN_MAPTILE_H

#include "../MapRenderedObject.h"
#include "../../utilities/pathfinding/Node.h"
#include "../../utilities/graphics/Animation.h"
#include "../../utilities/ByteStream.h"

#define FOG_TIMESTAMP_PERMANENT 0xffffffff
#define FOG_TIMESTAMP_OBSCURED 0

struct MapObjectFoWState
{
    uint16_t Health;
    int8_t Valid;
    sf::Sprite Sprite;
    
    //uint8_t Type;
    //std::string Type; // TODO store as uint8_t
};

class MapObject;
class Human;
class MapTile : public MapRenderedObject {
public:
    enum State {NotCollision, Collision};

    MapTile(uint32_t index, RenderObjectProperties* properties,
        sf::Vector2f position, float height, float height_multiplier, Map *map);

    MapTile(unsigned int index, const std::string &type, const ExTexture &texture,
            sf::Vector2f position, Map* mapHandle, float height = 0, float heightMultipler = 0);

    MapTile(const MapTile &mapTile);
    ~MapTile() override;

    static void registerForLua();

    void update(bool exactUpdate) override;

    unsigned int getIndex();

    MapObject* getObjectOnTile();
    void setObjectOnTile(MapObject *object);

    sf::Color getBaseColor();

    void addHuman(Human* human);
    void removeHuman(Human *human);

    Animation* getAnimation();
    bool getBuildBlock();

    int getHeight();
    void setHeight(float newHeight);
    sf::Vector2f getCenterPosition() const override;
    sf::Vector2f getSurfaceCenter() const;

    void setDefaultColor();

    void addNewPathfind(const std::string &id);
    void setNodeState(const std::string &id, Node::State newState);
    void setState(State newState);
    State getState();
    Node* getNode(const std::string &id);

    void setParent(const std::string &id, MapTile* newParent);
    MapTile* getParent(const std::string &id);

    std::vector<Human*>& getHumans();

    void Write(ByteStream* stream) const;

    // FOW
    uint32_t LastTimeVisited = 0;
    MapObjectFoWState LastKnownMapObjectState = {};

    int32_t CanBuild();

    sf::Sprite DebugTempSprite;

protected:
    std::map<std::string, Node>nodes;
    std::map<std::string, MapTile*>parents;

    //MapObject* object = nullptr;
    std::string ObjectStr;
    uint8_t TileType = 0;

    std::vector<Human*> humans;

    State state = State::NotCollision;
    Animation* animation = nullptr;

    bool synchronized = false;
    bool buildBlock = false;

    sf::Color colorBase = sf::Color::White;
    float colorMultipler = 1.0f;
    int height = 0;
    float heightMultipler = 1;
    unsigned int index = 0;

    SeasonState* loadSeasonState(sol::table& data, const std::string& type) override;
    void loadLuaValues(const ExTexture &texture) override;
};

#endif //FALLESWEN_MAPTILE_H
