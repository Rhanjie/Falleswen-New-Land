#include "Map.h"
#include "../gui/hud/Hud.h"
#include "../players/Player.h"
#include "../utilities/utilities.h"
#include "../debugInfrastructure/Debug.h"
#include "../utilities/TileIterator.h"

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

static IntBounds ComputeCullingBounds(Map* map, sf::Vector2f min, sf::Vector2f max)
{
    sf::Vector2i top_min = map->getTileIndex2D(sf::Vector2f(min.x, min.y));
    sf::Vector2i top_max = map->getTileIndex2D(sf::Vector2f(max.x, min.y));

    sf::Vector2i bottom_min = map->getTileIndex2D(sf::Vector2f(min.x, max.y));
    sf::Vector2i bottom_max = map->getTileIndex2D(sf::Vector2f(max.x, max.y));

    IntBounds result;
    result.min = sf::Vector2i(top_min.x, top_max.y);
    result.max = sf::Vector2i(bottom_max.x, bottom_min.y);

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

TileTexture TileTextureCache::CacheTexture(const sf::Texture* texture, sf::IntRect UV)
{
    if (Data.getSize().x == 0)
    {
        static const int32_t size = 512;
        static const uint32_t dummy[size][size] = {};

        TextureCount = 0;
        Data.create(size, size, (const sf::Uint8 *)dummy);

        TileSize = sf::Vector2i(64, 128);
    }

    TileTexture *result = &CachedTextures[texture];
    if (*result == 0)
    {
        *result = (TileTexture)++TextureCount;

        sf::Image Source = texture->copyToImage();
        sf::IntRect bounds = GetUV(*result);

        for (int32_t y = 0; y < TileSize.y; y++)
        {
            for (int32_t x = 0; x < TileSize.x; x++)
            {
                if (x < Source.getSize().x &&
                    y < Source.getSize().y)
                {
                    sf::Color color = Source.getPixel(UV.left + x, UV.top + y);
                    Data.setPixel(bounds.left + x, bounds.top + y, color);;
                }
            }
        }

        Texture.loadFromImage(Data);
        Logger::info("A tile texture was cached (" + std::to_string(*result) + ")");
    }

    
    return *result;
}

sf::IntRect TileTextureCache::GetUV(TileTexture texture)
{
#if 1
    int32_t pitch = Data.getSize().x / TileSize.x;
    int32_t index = (texture - 1);

    sf::Vector2i min;
    min.x = (index % pitch) * TileSize.x;
    min.y = (index / pitch) * TileSize.y;
    
    sf::IntRect result = {min.x, min.y, TileSize.x, TileSize.y};
#endif
    return result;
}

Map::Map(Player* player, Hud* hud)
    : hud(hud),
    seasonsManager(this, SeasonType::SPRING, sf::seconds(60)) {
    Owner = player;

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
    for (int i = firstIndex; i <= lastIndex; i++)
    {
        MapTile* tile = &tiles[i];        
        if (tile->currentSeason != currentSeason)
        {
            tile->changeSeason(currentSeason);

            RenderCache[i].Color = tile->getSprite().getColor();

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

void RenderData::DispatchRenderCommands(sf::VertexBuffer *buffer, sf::RenderTarget *target, const sf::Texture *texture)
{
    buffer->setPrimitiveType(sf::Quads);
    buffer->setUsage(sf::VertexBuffer::Stream);
    buffer->update(Vertices, (size_t)Count, 0);

    sf::RenderStates states = sf::RenderStates::Default;
    states.texture = texture;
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
    entry->Texture = object->getSprite().getTexture();
    entry->TileIndex = map->getIndexFromMapCoords(entry->MapPosition);

    sf::Vector2f Basis = object->getPosition();
    
    entry->UV = sf::IntRect(0, 0, 64, 32);

    entry->UV.left = (int32_t)(entry->Position.x - Basis.x);
    entry->UV.top = (int32_t)(entry->Position.y - Basis.y);

    return entry;
}

static void ExtendToUpperBoundry(Renderer::Tile* tile, MapObject *object)
{
    float min = object->getPosition().y;
    float max = tile->Position.y + 32;

    tile->Position.y = min;

    tile->UV.top = 0.0f;
    tile->UV.height = max - min;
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
            Renderer::Tile* entry = PushTile(Output, object, X, Size.y - 1, map, Size);
            sf::IntRect* UV = &entry->UV;
            UV->width /= 2;

            ExtendToUpperBoundry(entry, object);
        }

        for (int32_t Y = 0; Y < Size.y; Y++)
        {
            Renderer::Tile* entry = PushTile(Output, object, Size.x - 1, Y, map, Size);

            sf::IntRect* UV = &entry->UV;
            UV->width /= 2;
            UV->left += UV->width;
            entry->Position.x += UV->width;

            //
            int32_t max = std::min(
                (int32_t)object->getSprite().getTexture()->getSize().x,
                UV->left + UV->width);
            UV->width = max - UV->left;
            //

            ExtendToUpperBoundry(entry, object);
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

//
#if 0
void Map::render(sf::RenderTarget& window) {
float transparency = 0.5f;
const int32_t is_tile_visible = transparency < 1.0f;

std::vector<Human*>humansAboveBuilding;
std::vector<Renderer::Tile>entries;
for (int32_t index = firstIndex;
    index < lastIndex;
    index++)
{
    MapTile* tile = tiles.data() + index;
    if (isObjectVisible(tile->getPosition()) && is_tile_visible)
    {
        RenderTile(window, tile, humansAboveBuilding);

        if (Debug::GetBool("Render Tile Z Value"))
        {
            sf::Vector2i P = getMapCoordsFromIndex(tile->getIndex());
            char buffer[64] = "";
            sprintf(buffer, "%i", P.x + P.y);
            DEBUG::RenderText(window, tile->getPosition(), buffer);
        }

        MapObject* object = tile->getObjectOnTile();
        if (object)
        {
            if (object->getLowestTile() == tile)
            {
                Split(&entries, object, this);
            }
        }
    }
}

Sort(&entries);

const int32_t MakeObjectsTransparent = Debug::GetBool("Make Objects Transparent");
const int32_t RenderBoundingBoxes = Debug::GetBool("Render Bounding Boxes For Map Objects");

for (int32_t entry_index = 0;
    entry_index < entries.size();
    entry_index++)
{
    Renderer::Tile* entry = entries.data() + entry_index;
    sf::Color color = sf::Color::White;
#if _DEBUG
    if (MakeObjectsTransparent)
    {
        color = sf::Color(255, 255, 255, 150);
    }

    if (RenderBoundingBoxes && dynamic_cast<MapBuilding*>(entry->Data))
    {
        RenderOutlines(window, entry->Position, sf::Vector2f(entry->UV.width,
            entry->UV.height), sf::Color::Magenta);
    }
#endif
    RenderTexturedRectangle(window, entry->Position, entry->UV, entry->Texture, color);

    if (entry->Tiles)
    {
        for (int32_t tile_index = 0;
            tile_index < entry->TileCount;
            tile_index++)
        {
            MapTile* tile = entry->Tiles[0] + tile_index;
        }
    }
}
}
#endif
//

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
                A.MapPosition.x + A.MapPosition.y <
                B.MapPosition.x + B.MapPosition.y;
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

void Map::render(sf::RenderTarget &window) {
    //
    static int32_t Mode = RenderMode_Batched_UseTileCache;
    static int32_t SortMode = SortMode_Tiled;
    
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
        
        UI->Image(sf::FloatRect(0.0f, Cursor->Position.y, 512.0f, 512.0f), 0, sf::Color::Magenta);
        UI->Image(sf::FloatRect(0.0f, Cursor->Position.y, 512.0f, 512.0f), &TextureCache.Texture);
        Cursor->Advance(0.0f, 512.0f);

        Debug::End();
    }
    //

    FloatBounds view_bounds = {
        (viewableArea - (viewableAreaSize / 2.0f)) - sf::Vector2f(100.0f, 100.0f),
        (viewableArea + (viewableAreaSize / 2.0f)) + sf::Vector2f(100.0f, 100.0f)};
    //

    IntBounds bb = ComputeCullingBounds(this, viewableArea - (viewableAreaSize / 2.0f), viewableArea + (viewableAreaSize / 2.0f));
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
                window.draw(tile->getSprite());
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
            Debug::BeginPerformanceCounter("Alloc Vertex Memory");
            buffer.Vertices = (sf::Vertex*)malloc(buffer.MaxVertexCount * sizeof(*buffer.Vertices));
            assert(buffer.Vertices);
            Debug::EndPerformanceCounter();


            assert(RenderCache.size() == tiles.size());
            Debug::BeginPerformanceCounter("Render Tiles");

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

            buffer.DispatchRenderCommands(&VertexBuffer, &window, &TextureCache.Texture);
            Debug::EndPerformanceCounter();

            free(buffer.Vertices);
        }
        Debug::Print("Render Buffer : %i/%i (%.2f)", buffer.Count, buffer.MaxVertexCount,
            (float)buffer.Count / (float)buffer.MaxVertexCount);
    } break;
    }
    
    { // UserInteraction
        Owner->getInteraction().RenderBrush(window);
    }

    if (RenderObjects)
    {
        using namespace Renderer;
        std::vector<MapObject *>queue;

        Debug::BeginPerformanceCounter("Render Objects : Culling");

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
            RenderObjects_Default(window, queue);
        } break;
        case SortMode_Tiled:
        {
            RenderObjects_Tiled(window, queue, this);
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
