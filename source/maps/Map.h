#ifndef FALLESWEN_MAP_H
#define FALLESWEN_MAP_H

#include <SFML/Graphics/Texture.hpp>
#include "../utilities/Logger.h"
#include "../utilities/Camera.h"
#include "../utilities/graphics/ResourceManager.h"
#include "../utilities/graphics/ExColor.h"

#include "tiles/MapTile.h"
#include "objects/MapObject.h"
#include "objects/MapGrowablePlant.h"
#include "objects/buildings/MapBuilding.h"
#include "Shadow.h"

#include "../systems/SeasonsManager.h"
#include "../utilities/ByteStream.h"

struct IntBounds
{
    sf::Vector2i min;
    sf::Vector2i max;
};

struct FloatBounds
{
    sf::Vector2f min;
    sf::Vector2f max;
};

struct RenderData
{
    int32_t Count;
    int32_t MaxVertexCount;
    sf::Vertex* Vertices;

    inline void RenderTexturedRectangle(sf::Vector2f position, sf::Vector2f size,
        sf::Color color, const sf::Texture* texture, sf::IntRect UV);
    void DispatchRenderCommands(sf::VertexBuffer* buffer, sf::RenderTarget *target, const sf::RenderStates &states);
};

struct CachedTexture
{
    sf::Texture Texture;
    sf::Image Pixels;
};

typedef uint16_t TileTexture;
struct TileTextureCache
{
    std::array<CachedTexture, 8>Layers;

    TileTextureCache(void);
    //sf::Image Data;
    //sf::Texture Texture;
    uint16_t TextureCount = 0;
    std::map<uint8_t, TileTexture>CachedTextures;
    sf::Vector2i TileSize = sf::Vector2i(64, 32);
    sf::IntRect CacheTextures(sf::IntRect UV, const std::map<SeasonType,SeasonState>&textures, uint8_t ID, const sf::Texture *texture);
    sf::IntRect GetUV(TileTexture texture);
};

struct TileRenderData
{
    sf::Color Color;
    sf::IntRect UV;
    sf::Vector2f Position;
};

class Hud;
class Player;
class Map {
public:
    enum Size{SMALL, MEDIUM, BIG, VAST};
    enum Type{CONTINENTS, LAKES, ISLANDS, DESERT};
    enum ResourcesNum{LITTLE, NORMAL, RICH};
    enum CheckType{RECT, WHOLE, SURFACE};
    static const int TILE_WIDTH = 64, TILE_HEIGHT = 32;

    Map(Player* player, Hud* hud);
    void setOptions(Size size, Type type, ResourcesNum resourcesNum);
    void generate();
    void generatePlants();
    void reset();

    void updateSeasons(SeasonType seasonType, float T);
    void update(sf::Vector2f mousePosition, sf::View& view);


    //void render(sf::RenderTarget&window);
    void renderTiles(sf::RenderTarget&target);
    void renderObjects(sf::RenderTarget&target);

    bool isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize = sf::Vector2i(0, 0));

    unsigned int getTileIndex(sf::Vector2f position);
    sf::Vector2i GetMapPosition(sf::Vector2f position);
    sf::IntRect getBounds();

    MapTile* getTile(sf::Vector2f position, CheckType checkType);
    MapTile* getTile(unsigned int index);
    bool ifTileIsOnThePos(sf::Vector2f position, MapTile* tile, CheckType checkType);

    //void setChosenTile(std::string newId);
    //void setTile(const std::string newId, unsigned int index);

    std::string getObjectId(sf::Vector2f position);
    std::string getObjectIdFromAll(sf::Vector2f position);
    MapObject* getObject(sf::Vector2f position);
    MapObject* getObjectFromAll(sf::Vector2f position);
    MapObject* getObject(const std::string& id);

    sf::Vector2i GetMapIndex2i(sf::Vector2f position);
    MapTile* GetTile(sf::Vector2i position);

    MapObject* setObject(const std::string &newId, PlayerData& owner);
    MapObject* setObjectOnPosition(const std::string &newId, PlayerData& owner, sf::Vector2f position);
    MapObject* setObjectOnTiledPosition(const std::string &newId, PlayerData& owner, sf::Vector2i tiledPosition);
    MapObject* PlaceObject(const std::string& type, std::string ID, int32_t tile_index, Player &player);

    void removeObject(const std::string &id);

    void clearObjectInfo();

    Hud* getHud();
    sf::Vector2i getMapSize();
    sf::Vector2i getMapCoordsFromIndex(unsigned int index);
    unsigned int getIndexFromMapCoords(sf::Vector2i position);

    int getFirstVisibleTileIndex();
    int getLastVisibleTileIndex();

    uint8_t GetTileTypeIDFromString(const std::string& type);

    SeasonsManager* getSeasonsManager();
    
    void PushTile(const std::string& type, const sf::Vector2f& position, int32_t height, float height_multiplier);
    void Write(ByteStream* stream) const;
    void Read(ByteStream* stream, Player &player);
    void Clear();

    void RenderTile(sf::RenderTarget& target, MapTile* object, std::vector<Human*>& humans_above_the_building, RenderData *Out);

    // FOW
    void RevealFog(const sf::Vector2f& position, float range);
    void ClearFog(int32_t color = 0);
    void ClearPermanentFog(int32_t color = 0);
    void RevealFogPermanent(const sf::Vector2f& position, int32_t range);
    void UpdateVisibilityGrid();

    float DimTileAlpha = 0.5f;

    //

    void FlattenTerrain(sf::Vector2i at, int32_t range);
    int32_t DEBUG_DisableFogOfWar =
#if _DEBUG
        true;
#else
        false;
#endif

    void ChangeSnowDistributionSeed(int32_t seed);
    void UpdateObjectPositions(MapTile* tile, float oldHeight);
    
    std::vector<TileRenderData>RenderCache;
    TileTextureCache TextureCache;

    FloatBounds ComputeViewBounds(void);
    bool CanBePlaced(sf::Vector2i min, sf::Vector2i max);

    sf::Shader *Blend;
    sf::Clock Time;

    SeasonType season = SeasonType::SPRING;
private:
    inline void UpdateTimestampForTile(int32_t* mask, MapTile *data, int32_t x, int32_t y, int32_t offset);

    

    sf::Vertex Vertices[0xffff];
    sf::VertexBuffer VertexBuffer;

    uint8_t NextTileTypeID = 1;
    std::map<std::string, uint8_t>TileTypeTable;

    std::vector<MapTile> tiles;
    std::map<std::string, MapObject*> objects;

    SeasonsManager seasonsManager;
    Hud* hud;

    int firstIndex = 0;
    int lastIndex = 0;

    void UpdateTimestamp();
    int32_t Timestamp = 0;
    static constexpr int32_t TileFadeOutFrameDuration = 50;

    Size size = SMALL;
    Type type = CONTINENTS;
    ResourcesNum resourcesNum = LITTLE;
    int sizeX = 35, sizeY = 35;

    Player* Owner = 0;

    int objectIndex = 0;
    sf::Vector2f viewableArea, viewableAreaSize;

    std::vector<float>SnowDistributionMap;

    void choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId,
            sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool randomLevel = false);
};

#endif //FALLESWEN_MAP_H
