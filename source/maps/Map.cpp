#include "Map.h"
#include "../gui/hud/Hud.h"
#include "../players/Player.h"
#include "../utilities/utilities.h"
#include "../debugInfrastructure/Debug.h"
#include "../utilities/TileIterator.h"

Map::Map(Player* player, Hud* hud)
    : hud(hud),
    seasonsManager(this, SeasonType::SPRING, sf::seconds(60)) {
    Owner = player;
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
    for (int i = getFirstVisibleTileIndex(); i <= getLastVisibleTileIndex(); i++) {
        MapTile* tile = getTile(i);

        if (tile == nullptr)
            continue;

        float noise = 0.0f;
        if (!SnowDistributionMap.empty())
        {
            noise = SnowDistributionMap[tile->getIndex()];
        }

        float rounded_T = T;
        if (rounded_T >= noise || tile->getType() == "water")
        {
            tile->changeSeason(currentSeason);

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

    for (int i = firstIndex; i < lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition())) {
            tiles[i].update(true);
        }
    }

    for (auto& [id, object] : objects) {
        bool exactUpdate = this->isObjectVisible(object->getPosition());

        object->update(exactUpdate);
    }

    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();

    seasonsManager.update();
    UpdateTimestamp();
}

void Map::UpdateTimestamp() {
    constexpr float TimestampUpdateFrequency = 1.0f / 60.0f;
    Timestamp = (int32_t)floorf(DeltaTime::GetElapsedTime() / TimestampUpdateFrequency);
}

void Map::RenderTile(sf::RenderTarget &target, MapTile* tile, std::vector<Human*>&humans_above_the_building) {
    float T = tile->LastTimeVisited != 0 ? lerp(0.0f, 1.0f - DimTileAlpha,
        ((float)(Timestamp - tile->LastTimeVisited)) / (float)TileFadeOutFrameDuration)
        : 1.0f; // was never visited

    if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT) {
        T = 0.0f;
    }

    if (DEBUG_DisableFogOfWar) {

        T = 0.0f;
    }

    FadeOut(target, tile->getSprite(), T);

    {
        // Sprite
        {
            sf::Sprite* sprite = Owner->getInteraction().GetTileSprite(tile);
            if (sprite)
            {
                FadeOut(target, *sprite, T);
            }
        }
    }
}

void Map::render(sf::RenderTarget &window) {
    static sf::Font Font;

    {
        static int32_t Initialized = false;
        if (!Initialized)
        {
            bool result = Font.loadFromFile("assets/fonts/Inconsolata-Regular.ttf");
            assert(result);
            Initialized = true;
        }
    }

    std::vector<Human*>humansAboveBuilding;

    float T = 0.5f;

    std::vector<MapObject*> sorted = {};
    for (int i = firstIndex; i <= lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition())) {
            RenderTile(window, tiles.data() + i, humansAboveBuilding);

            MapObject* object = tiles[i].getObjectOnTile();
            if (object != nullptr && object->getLowestTile() == &tiles[i] && T < 1.0f /* isn't obscured by fog of war */) {
                sorted.emplace_back(object);
            }

            {

                {
                    sf::Vector2i P = getMapCoordsFromIndex(tiles[i].getIndex());
                    char buffer[64] = "";
                    sprintf(buffer, "%i", P.x + P.y);
                    sf::Text text;
                    text.setFillColor(sf::Color::White);
                    text.setFont(Font);
                    text.setPosition(tiles[i].getPosition());
                    text.setCharacterSize(14);
                    text.setString(buffer);
                    window.draw(text);
                }
            }
        }
    }

    std::sort(sorted.begin(), sorted.end(), [](const MapObject* a, const MapObject* b) -> bool
    {
            sf::Vector2i A = a->getMapCoords();
            sf::Vector2i B = b->getMapCoords();
            return A.x + A.y < B.x + B.y;
    });

    for (auto& object : sorted) {
        // Render MapObject

        humansAboveBuilding.clear();

        for (auto& tile : object->getTilesUnder()) {
            for (auto& human : tile->getHumans()){
                sf::Image image = object->getSprite().getTexture()->copyToImage();

                auto legPoint = sf::Vector2f(human->getPosition() - object->getPosition());
                auto rect = Rect(0, 0, image.getSize().x, image.getSize().y);

                if (!rect.contains(legPoint) || image.getPixel(legPoint.x, legPoint.y).a < 40){
                    humansAboveBuilding.emplace_back(human);
                }

                else window.draw(*human);
        /*else {
            
#if 0
            //if(tile->LastKnownMapObjectState.Valid)
            // Render LastKnownObjectState
            {
                FadeOut(target, tile->LastKnownMapObjectState.Sprite, T);
            }
#endif
            if (!object && T == 0.0f) {
                for (auto& human : tile->getHumans()) {
                    target.draw(*human);
                }*/
            }
        }

        for (auto& human : humansAboveBuilding) {
            window.draw(*human);
        }

        FadeOut(window, object->getSprite(), T);
    }

    /*else {
        // Render LastKnownObjectState

        //if(tile->LastKnownMapObjectState.Valid)
        {
            FadeOut(target, tile->LastKnownMapObjectState.Sprite, T);
        }

        if (!object && T == 0.0f) {
            for (auto& human : tile->getHumans()) {
                target.draw(*human);
            }
        }
    }*/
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
