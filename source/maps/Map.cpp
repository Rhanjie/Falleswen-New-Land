#include "Map.h"
#include "../gui/hud/Hud.h"
#include "../players/Player.h"
#include "../utilities/utilities.h"
#include "../debugInfrastructure/Debug.h"
#include "../utilities/TileIterator.h"

static IntBounds ComputeTileCullingBounds(Map* map, sf::Vector2f min, sf::Vector2f max)
{
    sf::Vector2i top_min = map->GetMapPosition(sf::Vector2f(min.x, min.y));
    sf::Vector2i top_max = map->GetMapPosition(sf::Vector2f(max.x, min.y));

    sf::Vector2i bottom_min = map->GetMapPosition(sf::Vector2f(min.x, max.y));
    sf::Vector2i bottom_max = map->GetMapPosition(sf::Vector2f(max.x, max.y));

    IntBounds result;
    result.min = sf::Vector2i(top_min.x, top_max.y);
    result.max = sf::Vector2i(bottom_max.x, bottom_min.y);

    result.min.x = std::max(result.min.x, 0);
    result.min.y = std::max(result.min.y, 0);

    return result;
}
#if 0
inline int32_t IsVisible(sf::Vector2f objPos, sf::Vector2f viewableArea, sf::Vector2f viewableAreaSize, sf::Vector2i objSize = sf::Vector2i(0, 0))
{
    int32_t result =
        (objPos.x >= viewableArea.x - viewableAreaSize.x / 2 - objSize.x - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x / 2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y / 2 - objSize.y - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y / 2 + 100);
    return result;

}
#endif

inline int32_t IsVisible(sf::Vector2f objPos, FloatBounds bb)
{
    int32_t result = (
        objPos.x >= bb.min.x &&
        objPos.x <= bb.max.x &&
        objPos.y >= bb.min.y &&
        objPos.y <= bb.max.y);
    return result;
}

TileTextureCache::TileTextureCache(void)
{
    for (CachedTexture& layer : Layers)
    {
        static const int32_t size = 512;
        static const uint32_t dummy[size][size] = {};

        layer.Pixels.create(size, size, (const sf::Uint8*)dummy);
        layer.Texture.create(size, size);
    }

    TileSize = sf::Vector2i(64, 128);
}

sf::IntRect TileTextureCache::CacheTextures(sf::IntRect UV, const std::map<SeasonType, SeasonState>& textures, uint8_t ID, const sf::Texture *texture)
{
    if (CachedTextures.find(ID) ==
        CachedTextures.end())
    {
        const TileTexture textureID = TextureCount;
        CachedTextures[ID] = textureID;

        int32_t layer_index = 0;
        int32_t texture_count = 0;

        for (const auto& it : textures)
        {
            const SeasonState& type = it.second;
            CachedTexture& layer = Layers[layer_index++];
            sf::Image Source;

            if (type.customTextureName.size() > 0)
            {
                ExTexture texture = ResourceManager::getTexture(type.customTextureName);
                Source = texture.copyToImage();
            }
            else
            {
                Source = texture->copyToImage();
            }

            int32_t row_count = 0;
            for (int32_t index = 0; index < Source.getSize().x / TileSize.x; index++)
            {
                sf::IntRect bounds = GetUV(textureID + index);
                for (int32_t y = 0; y < TileSize.y; y++)
                {
                    for (int32_t x = 0; x < TileSize.x; x++)
                    {
                        if (x < Source.getSize().x &&
                            y < Source.getSize().y)
                        {
                            const int32_t offset = index * TileSize.x;
                            sf::Color color = Source.getPixel(x + offset, y) * type.color->getColor();
                            layer.Pixels.setPixel(bounds.left + x, bounds.top + y, color);
                        }
                    }
                }

                row_count++;
            }

            texture_count = std::max(texture_count, row_count);
            layer.Texture.loadFromImage(layer.Pixels);
        }

        TextureCount += 8;
        Logger::info("A tile texture was cached (" + std::to_string(textureID) + ")");
    }

    sf::IntRect result = GetUV(CachedTextures[ID]);
    return result;
}

sf::IntRect TileTextureCache::GetUV(TileTexture texture)
{
#if 1
    int32_t pitch = Layers[0].Texture.getSize().x / TileSize.x;
    int32_t index = (texture);

    sf::Vector2i min;
    min.x = (index % pitch) * TileSize.x;
    min.y = (index / pitch) * TileSize.y;
    
    sf::IntRect result = {min.x, min.y, TileSize.x, TileSize.y};
#endif
    return result;
}

#include "../utilities/external/Noise.h"

Map::Map(Player* player, Hud* hud)
    : TextureCache(), hud(hud),
    seasonsManager(this, SeasonType::SPRING, sf::seconds(60)) {
    Owner = player;
    Blend = new sf::Shader();
    Blend->loadFromFile("assets/Shaders/blend.vs", "assets/Shaders/blend.ps");
    VertexBuffer.create(0xffff);
}

void Map::setOptions(Size size, Type type, ResourcesNum resourcesNum) {
    this->size = size;
    this->type = type;
    this->resourcesNum = resourcesNum;

    if (this->size == SMALL)   sizeX = sizeY = 70;
    else if (this->size == MEDIUM)  sizeX = sizeY = 160;
    else if (this->size == BIG)     sizeX = sizeY = 220;
    else if (this->size == VAST)    sizeX = sizeY = 300;

    this->generate();
}


void Map::updateSeasons(SeasonType currentSeason, float T) {
    if (season != currentSeason)
    {
        season = currentSeason;
        Time.restart();
    }
    
    for (int i = firstIndex; i <= lastIndex; i++)
    {
        MapTile* tile = &tiles[i];        
        if (tile->currentSeason != currentSeason)
        {
            tile->changeSeason(currentSeason);

            //RenderCache[i].Color = tile->getSprite().getColor();

            MapObject* object = tile->getObjectOnTile();
            if (object)
            {
                object->changeSeason(currentSeason);
            }
        }
    }
}

struct TileFillNode
{
    sf::Vector2i Position;
    int32_t Traversed;
    float PrevHeight;
};

struct TileFillOp
{
    std::map<int32_t, TileFillNode>Nodes;
    std::vector<TileFillNode>Queue;
    sf::Vector2i Origin;

    float TargetHeight;
    float Radius;

    int32_t MinStepHeight = 15;
    int32_t MaxStepHeight = 20;
    bool RandomizeStepHeight = true;

    bool EnableStepByStepDebugging = false;

    void Flood(int32_t X, int32_t Y, Map *map, std::vector<TileFillNode>* nodes, TileFillNode *parent);
};

static void UpdateTileHeight(Map* map, MapTile* tile, float height)
{
    if (tile)
    {
        tile->setHeight(height);
        map->UpdateObjectPositions(tile, height);
    }
}

void TileFillOp::Flood(int32_t X, int32_t Y, Map *map, std::vector<TileFillNode>*Out, TileFillNode *parent)
{
    const sf::Vector2i position(X, Y);
    TileFillNode& node = Nodes[map->getIndexFromMapCoords(position)];
    if (!node.Traversed)
    {
        node.Traversed = true;
        node.Position = position;

        MapTile* tile = map->GetTile(node.Position);
        if (tile)
        {
            float distance = Distance((sf::Vector2f)Origin, (sf::Vector2f)position);

            node.PrevHeight = tile->getHeight();
#if 1
            if (distance < Radius)
            {
                MapTile* tile = map->GetTile(node.Position);
                if (tile)
                {
                    UpdateTileHeight(map, tile, TargetHeight);
                    Out->push_back(node);
                }
            }
            else
            {
                MapTile* parent_tile = map->GetTile(parent->Position);

                float diff = tile->getHeight() - parent_tile->getHeight();
                float sign = diff >= 0.0f ? 1.0f : -1.0f;

                if (fabsf(diff) > (float)MaxStepHeight)
                {
                    int32_t step = MinStepHeight;
                    if (RandomizeStepHeight)
                    {
                        step = randInt(MinStepHeight, MaxStepHeight);
                    }

                    float new_height = parent_tile->getHeight() + ((float)step * sign);
                    UpdateTileHeight(map, tile, new_height);
                    Out->push_back(node);
                }
            }
#endif
        }
    }
}

static void SetTileColor(Map* map, sf::Vector2i position, sf::Color color = sf::Color(0, 255, 0, 150))
{
    MapTile* tile = map->GetTile(position);
    if (tile)
    {
        sf::Sprite* sprite = &tile->DebugTempSprite;
        sprite->setTexture(ResourceManager::getInstance().getTexture("empty_tile"));
        sprite->setColor(color);
    }
}

static void Advance(TileFillOp& OP, Map *map)
{
    auto& queue = OP.Queue;

    std::vector<TileFillNode>Out;
    for (int32_t index = 0; index < queue.size(); index++)
    {
        TileFillNode* node = queue.data() + index;
        OP.Flood(node->Position.x + 1, node->Position.y, map, &Out, node);
        OP.Flood(node->Position.x - 1, node->Position.y, map, &Out, node);
        OP.Flood(node->Position.x, node->Position.y + 1, map, &Out, node);
        OP.Flood(node->Position.x, node->Position.y - 1, map, &Out, node);
        OP.Flood(node->Position.x + 1, node->Position.y + 1, map, &Out, node);
        OP.Flood(node->Position.x - 1, node->Position.y + 1, map, &Out, node);
        OP.Flood(node->Position.x + 1, node->Position.y - 1, map, &Out, node);
        OP.Flood(node->Position.x - 1, node->Position.y - 1, map, &Out, node);
    }

    queue.clear();
    queue.insert(queue.end(), Out.begin(), Out.end());
    for (int32_t index = 0; index < Out.size(); index++)
    {
        queue.push_back(*(Out.data() + index));
    }
}

static void ChangeTerrainHeight(TileFillOp &OP, Map* map, float height, float radius, sf::Vector2i at)
{
    OP.Radius = radius;
    OP.Origin = at;
    
    MapTile* tile = map->GetTile(OP.Origin);
    if (tile)
    {
        OP.TargetHeight = height;
        OP.Nodes.clear();
        OP.Queue.clear();

        auto& node = OP.Queue.emplace_back(OP.Nodes[map->getIndexFromMapCoords(at)]);
        node.Traversed = true;
        node.Position = OP.Origin;

        if (!OP.EnableStepByStepDebugging)
        {
            while (OP.Queue.size() > 0)
            {
                Advance(OP, map);
            }
        }
    }
}

static float GetTileHeight(Map* map, sf::Vector2i P)
{
    float result = 0.0f;
    MapTile* tile = map->GetTile(P);
    if (tile)
    {
        result = tile->getHeight();
    }
    return result;
}

sf::Vector2i PickTile(Map *map, sf::Vector2f at)
{
    sf::Vector2i result;

    MapTile* tile = map->getTile(at, Map::WHOLE);
    if (tile)
    {
        result = map->getMapCoordsFromIndex(tile->getIndex());
    }

    return result;
}

void Map::update(sf::Vector2f mousePosition, sf::View &view) {

    static TileFillOp TileFillOP;

    static bool PickCursor = false;
    static bool ShowRadius = true;
    static bool DrawNodes = true;
    if (Debug::Begin("Terrain Topology"))
    {
        static int32_t X = 25, Y = 25;
        static int32_t Radius = 10;
        static int32_t StepHeight = 1;
        static bool DisableFOW = true;

        Debug::BeginLine();
        Debug::CheckBox("Step By Step Debugging", &TileFillOP.EnableStepByStepDebugging);
        if (TileFillOP.EnableStepByStepDebugging)
        {
            if (Debug::Button("Do Step"))
            {
                Advance(TileFillOP, this);
            }
        }
        Debug::EndLine();

        Debug::CheckBox("Render Traversed Nodes", &DrawNodes);
        Debug::CheckBox("Show Radius", &ShowRadius);
        Debug::CheckBox("Disable Fog of War", &DisableFOW);    
        DEBUG_DisableFogOfWar = DisableFOW;
     
        Debug::BeginLine();
        Debug::Text("Cursor Location =");
        Debug::I32(&X, "X");
        Debug::I32(&Y, "Y");
        if (Debug::Button("Pick"))
        {
            PickCursor = true;
        }
        if (PickCursor)
        {
            sf::Vector2i result = PickTile(this, Debug::CursorPosition);
            
            X = result.x;
            Y = result.y;
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                PickCursor = false;
            }
            SetTileColor(this, result, sf::Color::Red);
        }
        Debug::EndLine();

        Debug::BeginLine();
        Debug::I32(&Radius, "Radius");
        Debug::EndLine();

        Debug::BeginLine();
        Debug::Text("Step Height = ");
        Debug::I32(&TileFillOP.MinStepHeight, "Min");
        Debug::I32(&TileFillOP.MaxStepHeight, "Max");
        Debug::CheckBox("Randomize", &TileFillOP.RandomizeStepHeight);
        Debug::EndLine();

        Debug::Text("");
        Debug::Text("Tools:");
        Debug::BeginLine();
        Debug::I32(&StepHeight, "Height");

        sf::Vector2i CursorP = sf::Vector2i(X, Y);
        if (Debug::Button("Lower"))
        {
            ChangeTerrainHeight(TileFillOP, this, GetTileHeight(this, CursorP) - (float)StepHeight, (float)Radius, CursorP);
        }
        if (Debug::Button("Raise"))
        {
            ChangeTerrainHeight(TileFillOP, this, GetTileHeight(this, CursorP) + (float)StepHeight, (float)Radius, CursorP);
        }
        Debug::EndLine();
        Debug::BeginLine();
        if (Debug::Button("Even out"))
        {
            ChangeTerrainHeight(TileFillOP, this, GetTileHeight(this, CursorP), (float)Radius, CursorP);
        }
        if (Debug::Button("Lower to the sea level"))
        {
            ChangeTerrainHeight(TileFillOP, this, 0.0f, (float)Radius, CursorP);
        }
        if (Debug::Button("Restore"))
        {
            for (auto& It : TileFillOP.Nodes)
            {
                TileFillNode* Node = &It.second;
                MapTile* Tile = GetTile(Node->Position);
                UpdateTileHeight(this, Tile, Node->PrevHeight);
            }
        }
        Debug::EndLine();

        Debug::End();

        if (ShowRadius)
        {
            for (TileIterator It(sf::Vector2i(X, Y), (int32_t)Radius, getBounds());
                It.Valid;
                It.Advance())
            {
                if (It.InsideRadius())
                {
                    SetTileColor(this, It.At, sf::Color(0, 0, 255, 100));
                }
                if (It.OnCircumference())
                {
                    SetTileColor(this, It.At, sf::Color::Blue);
                }
            }
        }

        SetTileColor(this, sf::Vector2i(X, Y));

        if (DrawNodes)
        {
            for (auto& It : TileFillOP.Nodes)
            {
                TileFillNode* node = &(It.second);
                SetTileColor(this, node->Position, sf::Color(0, 255, 0, 50));
                //HighlightTile(this, node->Position, sf::Color(0, 0, 255, 150));
            }
            for (auto& It : TileFillOP.Queue)
            {
                SetTileColor(this, It.Position, sf::Color(0, 0, 255));
            }
        }
    }

    
    Debug::BeginPerformanceCounter("Update Map");

    hud->setStatement("");

    sf::Vector2 rightUpperCorner = sf::Vector2f(
            view.getCenter().x + view.getSize().x / 2 + TILE_WIDTH,
            view.getCenter().y - view.getSize().y / 2 - TILE_HEIGHT
    );

    firstIndex = this->getTileIndex(rightUpperCorner);
    float height = tiles[firstIndex].getHeight();
    rightUpperCorner.y -= height;
    firstIndex = this->getTileIndex(rightUpperCorner);


    sf::Vector2 leftDownCorner = sf::Vector2f(
            view.getCenter().x - view.getSize().x / 2 + TILE_WIDTH,
            view.getCenter().y + view.getSize().y / 2 + TILE_HEIGHT
    );

    lastIndex  = this->getTileIndex(leftDownCorner);
    height = tiles[lastIndex].getHeight();
    leftDownCorner.y += height;
    lastIndex = this->getTileIndex(leftDownCorner);

#if 0
    for (int i = firstIndex; i < lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition())) {
            tiles[i].update(true);
        }
    }



    for (auto& [id, object] : objects) {
        bool exactUpdate = this->isObjectVisible(object->getPosition());

        object->update(exactUpdate);
    }
#endif
    Debug::EndPerformanceCounter();

    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();

    Debug::BeginPerformanceCounter("Update Seasons");
    seasonsManager.update();
    Debug::EndPerformanceCounter();

    UpdateTimestamp();



}

void Map::UpdateTimestamp() {
    constexpr float TimestampUpdateFrequency = 1.0f / 60.0f;
    Timestamp = (int32_t)floorf(DeltaTime::GetElapsedTime() / TimestampUpdateFrequency);
}

static inline sf::Vertex* Push(RenderData* Data, int32_t count)
{
#if _DEBUG
    assert(Data->Count + count < Data->MaxVertexCount);
#endif
    sf::Vertex* result = Data->Vertices + Data->Count;
    Data->Count += count;
    return result;
}

inline void RenderData::RenderTexturedRectangle(sf::Vector2f position, sf::Vector2f size,
    sf::Color color, const sf::Texture* texture, sf::IntRect UV)
{
    sf::Vector2f min = position;
    sf::Vector2f max = min + size;

    sf::Vector2f UV_min(UV.left, UV.top);
    sf::Vector2f UV_max = UV_min + sf::Vector2f(UV.width, UV.height);

#if _DEBUG
    assert(Count < MaxVertexCount);
#endif
    sf::Vertex* vertices = Push(this, 4);
    vertices[0].position = sf::Vector2f(min.x, min.y);
    vertices[1].position = sf::Vector2f(max.x, min.y);
    vertices[2].position = sf::Vector2f(max.x, max.y);
    vertices[3].position = sf::Vector2f(min.x, max.y);

    vertices[0].color = color;
    vertices[1].color = color;
    vertices[2].color = color;
    vertices[3].color = color;

    vertices[0].texCoords = sf::Vector2f(UV_min.x, UV_min.y);
    vertices[1].texCoords = sf::Vector2f(UV_max.x, UV_min.y);
    vertices[2].texCoords = sf::Vector2f(UV_max.x, UV_max.y);
    vertices[3].texCoords = sf::Vector2f(UV_min.x, UV_max.y);
}

void RenderData::DispatchRenderCommands(sf::VertexBuffer *buffer, sf::RenderTarget *target, const sf::RenderStates &states)
{
    buffer->setPrimitiveType(sf::Quads);
    buffer->setUsage(sf::VertexBuffer::Stream);
    buffer->update(Vertices, (size_t)Count, 0);
    target->draw(*buffer, 0, Count, states);
}

void Map::RenderTile(sf::RenderTarget &target, MapTile* tile, std::vector<Human*>&humans_above_the_building, RenderData* Out) {
    float transparency = 1.0f; 
#if 0
    if (tile->LastTimeVisited > 0)
    {
        transparency =
            lerp(0.0f, 1.0f - DimTileAlpha, ((float)(Timestamp - tile->LastTimeVisited)) / (float)TileFadeOutFrameDuration);
    }

    if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT) {
        transparency = 0.0f;
    }
#endif
    transparency = 0.0f;

#if _DEBUG
    if (DEBUG_DisableFogOfWar) {

        transparency = 0.0f;
    }
#endif

    sf::Sprite &sprite = tile->getSprite();

    //Out->RenderTexturedRectangle(sprite.getPosition(), sprite.getPosition(),
    //    sprite.getColor(), sprite.getTexture(), sprite.getTextureRect());
    sprite.setColor(LerpColor(sprite.getColor(), sf::Color::Black, transparency));
    target.draw(sprite);
}

static void RenderOutlines(sf::RenderTarget& target, sf::Vector2f position, sf::Vector2f size, sf::Color color = sf::Color::White)
{
    sf::RectangleShape shape;
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineColor(color);
    shape.setOutlineThickness(0.5f);
    shape.setPosition(position);
    shape.setSize(size);
    target.draw(shape);
}

static void RenderOutlines(sf::RenderTarget& target, sf::FloatRect BB, sf::Color color = sf::Color::White)
{
    RenderOutlines(target, sf::Vector2f(BB.left, BB.top), sf::Vector2f(BB.width, BB.height));
}

namespace DEBUG
{
    static void RenderText(sf::RenderTarget& target, sf::Vector2f position, const char *string, sf::Color color = sf::Color::White)
    {
        static sf::Font Font;
        static int32_t WasInitialized = false;
        if (!WasInitialized)
        {
            bool result = Font.loadFromFile("assets/fonts/Inconsolata-Regular.ttf");
            assert(result);
            WasInitialized = true;
        }
    
        sf::Text text;
        text.setFillColor(sf::Color::White);
        text.setFont(Font);
        text.setPosition(position);
        text.setCharacterSize(14);
        text.setString(string);
        target.draw(text);
    }
}

namespace Renderer
{
    struct Tile
    {
        const sf::Texture* Texture;
        sf::IntRect UV;
        sf::Vector2f Position;
        sf::Vector2i MapPosition;
        int32_t TileIndex;

        MapObject* Data;
    };
}

static void RenderTexturedRectangle(sf::RenderTarget& target, sf::Vector2f position, 
    sf::IntRect UV, const sf::Texture* texture, sf::Color color = sf::Color::White)
{
    sf::Sprite sprite;
    sprite.setPosition(position);
    sprite.setTexture(*texture);
    sprite.setTextureRect(UV);
    sprite.setColor(color);
    target.draw(sprite);
}

static void ClampToY(Renderer::Tile* tile, MapObject* object)
{
    float min = object->getPosition().y;
    float max = min + (float)tile->Texture->getSize().y;

    tile->Position.y = min;

    tile->UV.top = 0.0f;
    tile->UV.height = max - min;
}

static Renderer::Tile* PushTile(std::vector<Renderer::Tile>* Output, MapObject* object, Map *map, sf::Vector2i Size)
{
    Renderer::Tile* result = &Output->emplace_back();
    result->MapPosition = (map->getMapCoordsFromIndex(object->getLowestTile()->getIndex()) - (Size - sf::Vector2i(1, 1)));
    result->Position = object->getPosition();
    result->Texture = object->getSprite().getTexture();
    result->UV = object->getSprite().getTextureRect();
    result->Data = object;
    result->TileIndex = map->getIndexFromMapCoords(result->MapPosition);
    return result;
}

static Renderer::Tile *PushTile(std::vector<Renderer::Tile>* Output, MapObject* object,
    int32_t X, int32_t Y, Map* map, sf::Vector2i Size)
{
    Renderer::Tile* entry = PushTile(Output, object, map, Size);
    entry->MapPosition += sf::Vector2i(X, Y);
    entry->Position = map->GetTile(entry->MapPosition)->getPosition();
    entry->TileIndex = map->getIndexFromMapCoords(entry->MapPosition);

   entry->UV.width = 32;
   entry->UV.left = (int32_t)(entry->Position.x - object->getPosition().x);
   ClampToY(entry, object);

    return entry;
}

static void SplitIntoTiles(std::vector<Renderer::Tile>* Output, MapObject* object, Map *map)
{
    sf::Vector2i Size = object->getTiledSize();
    if (Size.x == 1 && Size.y == 1)
    {
        PushTile(Output, object, map, Size);
    }
    else
    {   
        for (int32_t X = 0; X < Size.x; X++)
        {
            PushTile(Output, object, X, Size.y - 1, map, Size);
        }

        for (int32_t Y = 0; Y < Size.y; Y++)
        {
            Renderer::Tile* entry = PushTile(Output, object, Size.x - 1, Y, map, Size);

            sf::IntRect* UV = &entry->UV;
            UV->left += UV->width;
            entry->Position.x += UV->width;

            // ClampX()
            int32_t max = std::min(
                (int32_t)object->getSprite().getTexture()->getSize().x,
                UV->left + UV->width);
            UV->width = max - UV->left;
            //
        }
    }
}

static void Sort(std::vector<Renderer::Tile>* Output)
{
    std::sort(Output->begin(), Output->end(), [](const Renderer::Tile& a, const Renderer::Tile& b) -> bool
        {
            sf::Vector2i A = a.MapPosition;
            sf::Vector2i B = b.MapPosition;
            
            int32_t Z1 = A.x + A.y;
            int32_t Z2 = B.x + B.y;
            
            int32_t result = false;
            if (Z1 == Z2)
            {
                result = A.x < B.x;
            }
            else
            {
                result = Z1 < Z2;
            }
            return result;
        });
}

enum RenderMode
{
    RenderMode_Default,
    RenderMode_Batched_UseTileCache,
    RenderMode_Count,
};

const char* RenderMode_Names[RenderMode_Count] =
{
    "DEFAULT",
    "BATCHED+USE RENDER CACHE",
};

static inline void RenderTexturedRectangleUnsafe(RenderData *Data, sf::Vector2f position, sf::Vector2f size,
    sf::Color color, const sf::Texture* texture, sf::IntRect UV)
{
    sf::Vector2f min = position;
    sf::Vector2f max = min + size;

    sf::Vector2f UV_min(UV.left, UV.top);
    sf::Vector2f UV_max = UV_min + sf::Vector2f(UV.width, UV.height);

#if _DEBUG
    
    assert(Data->Count < Data->MaxVertexCount);
#endif
    sf::Vertex* vertices = Push(Data, 4);
    vertices[0].position = sf::Vector2f(min.x, min.y);
    vertices[1].position = sf::Vector2f(max.x, min.y);
    vertices[2].position = sf::Vector2f(max.x, max.y);
    vertices[3].position = sf::Vector2f(min.x, max.y);

    vertices[0].color = color;
    vertices[1].color = color;
    vertices[2].color = color;
    vertices[3].color = color;

    vertices[0].texCoords = sf::Vector2f(UV_min.x, UV_min.y);
    vertices[1].texCoords = sf::Vector2f(UV_max.x, UV_min.y);
    vertices[2].texCoords = sf::Vector2f(UV_max.x, UV_max.y);
    vertices[3].texCoords = sf::Vector2f(UV_min.x, UV_max.y);
}


static inline void RenderTexturedRectangle(RenderData* Data, sf::Vector2f position, sf::Vector2f size,
    sf::Color color, const sf::Texture* texture, sf::IntRect UV)
{
    if (Data->Count + 4 < Data->MaxVertexCount)
    {
        RenderTexturedRectangleUnsafe(Data, position, size,
            color, texture, UV);
    }
}

enum SortMode
{
    SortMode_Default,
    SortMode_Tiled,
    SortMode_Count,
};

const char* SortMode_Names[SortMode_Count] = 
{
    "DEFAULT",
    "TILED",
};

static bool RenderObjects = true;
static bool RenderBoundingBoxes = false;

static void RenderObjects_Default(sf::RenderTarget &target, std::vector<MapObject*>&objects)
{
    std::stable_sort(objects.begin(), objects.end(), [](const MapObject* A, const MapObject* B) -> bool
        {
            int32_t result = A->GetLoIndex() < B->GetLoIndex();
            return result;
        });

    for (auto& It : objects)
    {
        target.draw(It->getSprite());
    }
}

static void RenderObjects_Tiled(sf::RenderTarget &target, std::vector<MapObject*>&objects, Map *map)
{
    using namespace Renderer;
    std::vector<Tile>queue;
    for (auto& object : objects)
    {
        SplitIntoTiles(&queue, object, map);
    }

    std::stable_sort(queue.begin(), queue.end(), [](const Tile& A, const Tile& B) -> bool
        {
            int32_t result =
                std::make_pair(A.MapPosition.x + A.MapPosition.y, A.TileIndex) <
                std::make_pair(B.MapPosition.x + B.MapPosition.y, B.TileIndex);
            return result;
        });

    for (auto& entry : queue)
    {
        RenderTexturedRectangle(
            target,
            entry.Position,
            entry.UV,
            entry.Texture,
            sf::Color::White);
        if (dynamic_cast<MapBuilding *>(entry.Data) && RenderBoundingBoxes)
        {
            RenderOutlines(
                target,
                entry.Position,
                sf::Vector2f(entry.UV.width, entry.UV.height),
                sf::Color::Magenta);
        }
    }
}

static int32_t Mode = RenderMode_Batched_UseTileCache;
static int32_t SortMode = SortMode_Tiled;

static FloatBounds GetViewBounds(void);

FloatBounds Map::ComputeViewBounds(void)
{
    FloatBounds result = {
    (viewableArea - (viewableAreaSize / 2.0f)) - sf::Vector2f(100.0f, 100.0f),
    (viewableArea + (viewableAreaSize / 2.0f)) + sf::Vector2f(100.0f, 100.0f) };
    return result;
}

bool Map::CanBePlaced(sf::Vector2i min, sf::Vector2i max)
{
    int32_t result = true;
    for (int32_t y = min.y; y <= max.y; y++)
    {
        for (int32_t x = min.x; x <= max.x; x++)
        {
            MapTile* const tile = GetTile(sf::Vector2i(x, y));
            if ((!tile) || (tile && !tile->IsEmpty()))
            {
                result = false;
                goto Return;
            }
        }
    }
Return:
    return result;
}

static const sf::Texture& MatchTileSet(const TileTextureCache &cache, SeasonType season_type)
{
    const int32_t index = (int32_t)season_type - 1;
    const sf::Texture& result = cache.Layers[index].Texture;
    return result;
}

static SeasonType GetPrevSeason(SeasonType type) // TODO() -> SeasonsManager.h
{
    int32_t result = (int32_t)type - 1;
    if (result <= (int32_t)SeasonType::NONE)
    {
        result = (int32_t)SeasonType::WINTER;
    }
    return (SeasonType)result;
}

static void SetupTransition(sf::Shader& shader, sf::RenderStates& states, const TileTextureCache &textures, SeasonsManager &seasons, float time)
{
    {
        sf::Texture* texture = &ResourceManager::getTexture("noise");
        texture->setRepeated(true);
        shader.setUniform("Noise", *texture);
    }

    {
        sf::Texture* texture = &ResourceManager::getTexture("clouds");
        texture->setRepeated(true);
        shader.setUniform("Clouds", *texture);
    }

    states.texture = &textures.Layers[0].Texture;

    shader.setUniform("TextureA", MatchTileSet(textures, GetPrevSeason(seasons.getCurrentSeason())));
    shader.setUniform("TextureB", MatchTileSet(textures, seasons.getCurrentSeason()));

    shader.setUniform("TransitionTime", ((time) * 0.5f) + 0.5f);
    shader.setUniform("Time", ((float)(DeltaTime::GetElapsedTime()) * 0.5f) + 0.5f);

    states.shader = &shader;
}

void Map::renderTiles(sf::RenderTarget& target)
{
    if (Debug::Begin("Renderer", 512.0f))
    {
        Interface::UserInterface* UI = Debug::GetCurrentContext()->UI;
        Interface::AutoLayoutCursor* Cursor = UI->GetLayoutCursor();

        Debug::BeginLine();
        Mode = Debug::ComboBox("Render Mode", RenderMode_Names,
            RenderMode_Count, Mode);
        Debug::Text(" : RENDERER");
        Debug::EndLine();

        Debug::BeginLine();
        SortMode = Debug::ComboBox("Sort Mode", SortMode_Names, SortMode_Count, SortMode);
        Debug::Text(" : SORTER");
        Debug::EndLine();

        Debug::BeginLine();
        Debug::CheckBox("Render Objects !!! SLOW !!!", &RenderObjects);
        Debug::CheckBox("Render Bounding Boxes", &RenderBoundingBoxes);
        Debug::EndLine();

        static int32_t layer_index = 0;
        Debug::I32(&layer_index, "layer_index");
        UI->Image(sf::FloatRect(0.0f, Cursor->Position.y, 512.0f, 512.0f), 0, sf::Color::Magenta);
        UI->Image(sf::FloatRect(0.0f, Cursor->Position.y, 512.0f, 512.0f), &TextureCache.Layers[layer_index].Texture);
        Cursor->Advance(0.0f, 512.0f);

        Debug::End();
    }


    //

    IntBounds bb = ComputeTileCullingBounds(this, viewableArea - (viewableAreaSize / 2.0f), viewableArea + (viewableAreaSize / 2.0f));
    switch (Mode)
    {
    case RenderMode_Default:
    {
        Debug::BeginPerformanceCounter("Render Tiles");

        int32_t pitch = sizeX;
        for (int32_t i = firstIndex; i <= lastIndex; i++)
        {
            MapTile* tile = &tiles[i];
            if (this->isObjectVisible(tile->getPosition()))
            {
                //RenderTile(window, tiles.data() + i, humansAboveBuilding, 0);
                target.draw(tile->getSprite());
            }
        }

        Debug::EndPerformanceCounter();
    } break;
    case RenderMode_Batched_UseTileCache:
    {
        RenderData buffer = {};
        const int32_t VerticesPerTile = 4;
        buffer.MaxVertexCount = (((bb.max.x - bb.min.x) * (bb.max.y - bb.min.y))) * VerticesPerTile;
        if (buffer.MaxVertexCount > 0)
        {
            buffer.Vertices = (sf::Vertex*)malloc(buffer.MaxVertexCount * sizeof(*buffer.Vertices));
            assert(buffer.Vertices);

            assert(RenderCache.size() == tiles.size());
            Debug::BeginPerformanceCounter("Render Tiles");

            FloatBounds view_bounds = ComputeViewBounds();

            int32_t pitch = sizeX;
            for (int32_t y = bb.min.y; y < bb.max.y; y++)
            {
                for (int32_t x = bb.min.x; x < bb.max.x; x++)
                {
                    TileRenderData* tile = &RenderCache[(y * pitch) + x];
                    if (IsVisible(tile->Position, view_bounds))
                    {
                        RenderTexturedRectangleUnsafe(
                            &buffer,
                            tile->Position,
                            sf::Vector2f(tile->UV.width, tile->UV.height),
                            tile->Color,
                            0,
                            tile->UV);
                    }
                }
            }

            assert(buffer.Count < buffer.MaxVertexCount);

            //

            Debug::EndPerformanceCounter();

            sf::RenderStates states = sf::RenderStates::Default;
            SetupTransition(*Blend, states, TextureCache, seasonsManager, Time.getElapsedTime().asSeconds());

            Debug::BeginPerformanceCounter("Dispatch GPU Commands");
            buffer.DispatchRenderCommands(&VertexBuffer, &target, states);
            Debug::EndPerformanceCounter();
            //

            

            free(buffer.Vertices);
        }
        Debug::Print("Render Buffer : %i/%i (%.2f)", buffer.Count, buffer.MaxVertexCount,
            (float)buffer.Count / (float)buffer.MaxVertexCount);
    } break;
    }
}

void Map::renderObjects(sf::RenderTarget& target)
{
    if (RenderObjects)
    {
        using namespace Renderer;
        std::vector<MapObject*>queue;

        Debug::BeginPerformanceCounter("Render Objects : Culling");

        FloatBounds view_bounds = ComputeViewBounds();
        for (auto& It : this->objects)
        {
            MapObject* object = It.second;
            if (IsVisible(object->getPosition(), view_bounds))
            {
                queue.emplace_back(object);
            }
        }

        Debug::EndPerformanceCounter();

        Debug::BeginPerformanceCounter("Render Objects");
        switch (SortMode)
        {
        case SortMode_Default:
        {
            RenderObjects_Default(target, queue);
        } break;
        case SortMode_Tiled:
        {
            RenderObjects_Tiled(target, queue, this);
        } break;
        }
        Debug::EndPerformanceCounter();

        //
    }
}

void Map::reset() {
    for (auto tile : tiles) {
        tile.setObjectOnTile(nullptr);
    }

    tiles.clear();

    for (auto& object : objects) {
        delete object.second;
    }

    objects.clear();
}

/**
 * Check if object is visible
 * @param sf::Vector2i objPos
 * @return true|false
 */
bool Map::isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x / 2 - objSize.x - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x / 2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y / 2 - objSize.y - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y / 2 + 100);
}

/**
 * Choice the map object type from the given arguments
 * @param const std::string& typeId
 * @param const std::string& uniqueId
 * @param sf::Vector2f position
 * @param std::vector<MapTile*> &tilesUnder
 * @param PlayerData* owner
 */
void Map::choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool randomLevel) {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

    bool isSynchronized = false;

    if (lua[typeId] != sol::nil) {
        sol::table data = lua[typeId];

        if (owner != nullptr) {
            if (data.get<std::string>("objectType") == "building") {
                objects.insert(std::make_pair(uniqueId, new MapBuilding(typeId, uniqueId,
                        ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

                return;
            }
        }

        if (data.get<std::string>("objectType") == "plant") {
            objects.insert(std::make_pair(uniqueId, new MapGrowablePlant(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, randomLevel)));

            objects[uniqueId]->init(hud);
            return;
        }

        if (data.get<std::string>("textureType") == "animation") {
            if (data["synchronizedAnim"] != sol::nil)
                isSynchronized = data["synchronizedAnim"];
        }
    }

    objects.insert(std::make_pair(uniqueId, new MapObject(typeId, uniqueId,
            ResourceManager::getTexture(typeId), position, this, tilesUnder, true, isSynchronized)));

    objects[uniqueId]->init(hud);
}

void Map::clearObjectInfo() {
    hud->setTargetInfo("", "");
}