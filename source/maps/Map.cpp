#include "Map.h"
#include "../gui/hud/Hud.h"

/**
 * Loading map assets
 */

Map::Map(const std::string& size, const std::string& type, const std::string& numOfResources, PlayerData* player, Hud* hud)
    : mapInteraction(this)
    , player(player)
    , hud(hud) {

    this->setOptions(size, type, numOfResources);
}

void Map::setOptions(const std::string &size, const std::string &type, const std::string& numOfResources) {
    this->size = size;                      //SMALL, MEDIUM, BIG, HUGE
    this->type = type;                      //CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    this->numOfResources = numOfResources;  //LITTLE, MEDIUM, HIGH

    if      (this->size == "SMALL")     sizeX = sizeY = 35;
    else if (this->size == "MEDIUM")    sizeX = sizeY = 80;
    else if (this->size == "BIG")       sizeX = sizeY = 150;
    else if (this->size == "HUGE")      sizeX = sizeY = 300;

    else {
        Logger::error("Unknown map size");
        sizeX = sizeY = 35;
    }

    /** [RESET ZONE] **/
    drawable.clear();
    chosenTiles.clear();
    chosenObject = nullptr;

    needUpdate = true;
    mapInteraction.setChosenObject("");
    player->reset();

    this->generate();
    this->sortObjects();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    hud->setStatement("");
    mapInteraction.selectTileAndObject(this, mousePosition);

    //TODO: Improve performance
    firstIndex = this->getTileIndex(
            sf::Vector2f(view.getCenter().x + view.getSize().x / 2,
                         view.getCenter().y - view.getSize().y / 2));
    lastIndex  = this->getTileIndex(
            sf::Vector2f(view.getCenter().x - view.getSize().x / 2 + TILE_WIDTH,
                         view.getCenter().y + view.getSize().y / 2 + TILE_HEIGHT));

    if (firstIndex < 0)
        firstIndex = 0;

    if (lastIndex >= tiles.size())
        lastIndex = (int)tiles.size() - 1;

    for (int i = firstIndex; i < lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition()))
            tiles[i].update();
    }

    for (auto &sprite : objects)
        (sprite.second)->update();

    // we can store pointer to sf::View inside the Map class instead of this variables
    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();

    if (clock.getElapsedTime() >= sf::seconds(0.05) || needUpdate) {
        if (needUpdate)
            needUpdate = false;

        drawable.clear();
        for (int i = firstIndex; i < lastIndex; i++) {
            if (this->isObjectVisible(tiles[i].getPosition()) && tiles[i].getObjectOnTile() != nullptr)
                drawable.emplace_back(tiles[i].getObjectOnTile());
        }

        //TODO: Add getHumans() method
        for (auto &human : player->humans) {
            if (this->isObjectVisible((human.second)->getPosition(), (human.second)->getSize())) {
                drawable.emplace_back(human.second);
            }
        }

        this->sortObjects();
        clock.restart();
    }
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (int i = firstIndex; i <= lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition()))
            window.draw(tiles[i]);
    }

    for (auto &detail : details) {
        if (isObjectVisible(detail.getPosition()))
            window.draw(detail);
    }

    for (auto &object : drawable) {
        if (object != nullptr)
            window.draw(*object);
    }

    window.draw(mapInteraction.getChosenObject());
}

/**
 * Check if object is visible
 * @param sf::Vector2i objPos
 * @return true|false
 */
bool Map::isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - objSize.x - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - objSize.y - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2 + 100);
}

/**
 * Choice the map object type from the given arguments
 * @param const std::string& typeId
 * @param const std::string& uniqueId
 * @param sf::Vector2f position
 * @param std::vector<MapTile*> &tilesUnder
 * @param PlayerData* owner
 */
void Map::choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner) {
    if (owner != nullptr &&
        ResourceManager::getRawAttribute(typeId, "objectType") != sol::nil &&
        ResourceManager::getRawAttribute(typeId, "objectType").as<std::string>() == "building") {

        this->choiceGoodBuildingType(typeId, uniqueId, position, tilesUnder, owner);
    }

    else if (ResourceManager::getRawAttribute(typeId, "textureType") != sol::nil) {
        if (ResourceManager::getRawAttribute(typeId, "textureType").as<std::string>() == "animation") {
            if (ResourceManager::getRawAttribute(typeId, "synchronizedAnim") != sol::nil &&
                ResourceManager::getRawAttribute(typeId, "synchronizedAnim").as<std::string>() == "true") {
                objects.insert(std::make_pair(uniqueId, new MapObjectAnimated(typeId, uniqueId,
                        ResourceManager::getTexture(typeId), position, this, tilesUnder, true, true)));
            }

            else objects.insert(std::make_pair(uniqueId, new MapObjectAnimated(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder)));
        }

        else if (ResourceManager::getRawAttribute(typeId, "objectType") != sol::nil &&
                 ResourceManager::getRawAttribute(typeId, "objectType").as<std::string>() == "plant") {
            objects.insert(std::make_pair(uniqueId, new MapGrowablePlant(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder)));
        }
    }

    else objects.insert(std::make_pair(uniqueId, new MapObject(typeId, uniqueId,
            ResourceManager::getTexture(typeId), position, this, tilesUnder)));
}

/**
 * Choice the map building type from the given arguments
 * @param const std::string& typeId
 * @param const std::string& uniqueId
 * @param sf::Vector2f position
 * @param std::vector<MapTile*> &tilesUnder
 * @param PlayerData* owner
 */
void Map::choiceGoodBuildingType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner) {
    if (owner != nullptr) {
        objects.insert(std::make_pair(uniqueId, new MapBuilding(typeId, uniqueId,
                ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        /*if (typeId == "cityHall")
            objects.insert(std::make_pair(uniqueId, new MapCityHall(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "house")
            objects.insert(std::make_pair(uniqueId, new MapHouse(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "woodCamp")
            objects.insert(std::make_pair(uniqueId, new MapWoodCamp(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "farm")
            objects.insert(std::make_pair(uniqueId, new MapFarm(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));
                    */
    }
}

/**
 * Sort all visible objects on the map (only visible)
 */
void Map::sortObjects() {
    std::sort(drawable.begin(), drawable.end(), MapObject::isHigherThanFirst);
}

/**
 * Method to handle player's action on the map
 */
void Map::interact(PlayerData& owner) {
    hud->setTargetInfo("", "");

    std::string name = "";
    MapObject* object = nullptr;

    if (mapInteraction.getChosenID().empty()) {
        if (chosenObject != nullptr) {
            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr) {
                 hud->setTargetInfo(building->getName(), building->getFullDesc(), building);
            }

            else hud->setTargetInfo(chosenObject->getType(), "");
        }

        else if(chosenTiles[0] != nullptr)
            hud->setTargetInfo(chosenTiles[0]->getType(), "");
    }

    //TODO: Improve deleting objects
    else if (mapInteraction.getChosenID() == "delete") {
        if (chosenObject != nullptr && chosenObject->getType() != "cityHall") {
            for (auto tileUnder : chosenObject->getTilesUnder()) {
                if (tileUnder != nullptr) {
                    auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                    hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tileUnder->getType());
                }
            }

            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr)
                 owner.deleteBuilding(building);

            this->removeSelectedObject();
        }
    }

    else if ((object = mapInteraction.buildObject(owner)) != nullptr){
        auto building = dynamic_cast<MapBuilding*>(object);

        for (auto tileUnder : chosenTiles) {
            if (tileUnder != nullptr) {
                auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                if (building != nullptr)
                     hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, owner.getColor());
                else hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, sf::Color::Green);
            }
        }

        if(building != nullptr) {
            if(mapInteraction.getChosenID() == "cityHall" && owner.getCityHall() == nullptr) {
                mapInteraction.setChosenObject("");
            }

            owner.registerBuilding(building);
        }
    }
}