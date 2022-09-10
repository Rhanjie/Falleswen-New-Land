#include "Map.h"
#include "../gui/hud/Hud.h"
#include "../players/Player.h"
#include "../utilities/utilities.h"


Map::Map(Player* player, Hud* hud)
    : hud(hud),
    seasonsManager(this, SeasonType::SPRING, sf::seconds(60)) {
    Owner = player;
}

void Map::setOptions(Size size, Type type, ResourcesNum resourcesNum) {
    this->size = size;
    this->type = type;
    this->resourcesNum = resourcesNum;

    if      (this->size == SMALL)   sizeX = sizeY = 70;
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

void Map::update(sf::Vector2f mousePosition, sf::View &view) {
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
    /*static sf::Font Font;

    {
        static int32_t Initialized = false;
        if (!Initialized)
        {
            bool result = Font.loadFromFile("assets/fonts/Inconsolata-Regular.ttf");
            assert(result);
            Initialized = true;
        }
    }*/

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
        }
    }

    sortObjects(sorted);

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
            }
        }

        for (auto& human : humansAboveBuilding) {
            window.draw(*human);
        }

        FadeOut(window, object->getSprite(), T);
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

bool Map::sortObjects(std::vector<MapObject*>& objectsToSort) {
    //std::vector<MapObject*> copied = objectsToSort;

    for (int i = 0; i < objectsToSort.size() - 1; i++) {
        for (int j = i + 1; j < objectsToSort.size(); j++) {
            if (objectsToSort[i]->getTiledSize().x == 1 && objectsToSort[i]->getTiledSize().y == 1) {
                continue;
            }

            auto aMin = objectsToSort[i]->getMapCoordsMin(); //obiekt pierwszy
            auto aMax = objectsToSort[i]->getMapCoordsMax();

            auto bMin = objectsToSort[j]->getMapCoordsMin(); //obiekt sprawdzany
            auto bMax = objectsToSort[j]->getMapCoordsMax();

            if (bMin.x > aMax.x && (inRange(bMin.y, aMin.y, aMax.y) || inRange(bMax.y, aMin.y, aMax.y))) {
                auto& temp = objectsToSort[i];
                objectsToSort[j] = objectsToSort[i];
                objectsToSort[i] = temp;

                i++;
                //j++;
            }
        }
    }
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
