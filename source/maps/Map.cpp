#include "Map.h"
#include "../gui/hud/Hud.h"

Map::Map(Player* player, Hud* hud)
    : mapInteraction(this)
    , player(player)
    , hud(hud) {
}

void Map::setOptions(Size size, Type type, ResourcesNum resourcesNum) {
    this->size = size;
    this->type = type;
    this->resourcesNum = resourcesNum;

    if      (this->size == SMALL)   sizeX = sizeY = 70;
    else if (this->size == MEDIUM)  sizeX = sizeY = 140;
    else if (this->size == BIG)     sizeX = sizeY = 200;
    else if (this->size == VAST)    sizeX = sizeY = 300;

    /** [RESET ZONE] **/

    mapInteraction.setChosenObject("");
    player->reset();

    this->generate();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    hud->setStatement("");
    mapInteraction.selectTileAndObject(mousePosition);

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
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    std::vector<Human*>humansAboveBuilding;

    for (int i = firstIndex; i <= lastIndex; i++) {
        if (this->isObjectVisible(tiles[i].getPosition())) {
            window.draw(tiles[i]);

            MapObject* object = tiles[i].getObjectOnTile();
            if (object != nullptr && object->getLowestTile() == &tiles[i]) {
                humansAboveBuilding.clear();

                for (auto& tile : object->getTilesUnder()) {
                    for (auto &human : tile->getHumans()) {
                        sf::Image image = object->getSprite().getTexture()->copyToImage();

                        auto legPoint = sf::Vector2f(human->getPosition() - object->getPosition());
                        auto rect = Rect(0, 0, image.getSize().x, image.getSize().y);

                        if (!rect.contains(legPoint) || image.getPixel(legPoint.x, legPoint.y).a < 40) {
                            humansAboveBuilding.emplace_back(human);
                        }

                        else window.draw(*human);
                    }
                }

                window.draw(*object);

                for (auto &human : humansAboveBuilding) {
                    window.draw(*human);
                }
            }

            else if (object == nullptr) {
                for (auto& human : tiles[i].getHumans()) {
                    window.draw(*human);
                }
            }
        }
    }

    window.draw(mapInteraction.getChosenObject());

    if (mapInteraction.isSelectionMode()) {
        mapInteraction.renderSelectionRect(window);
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
void Map::choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner) {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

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
                    ResourceManager::getTexture(typeId), position, this, tilesUnder)));

            objects[uniqueId]->init();

            return;
        }

        bool isSynchronized = false;
        if (data.get<std::string>("textureType") == "animation") {
            if (data["synchronizedAnim"] != sol::nil)
                isSynchronized = data["synchronizedAnim"];
        }

        objects.insert(std::make_pair(uniqueId, new MapObject(typeId, uniqueId,
                ResourceManager::getTexture(typeId), position, this, tilesUnder, true, isSynchronized)));

        objects[uniqueId]->init();
    }
}

/**
 * Method to handle player's action on the map
 */
void Map::interact(PlayerData& member) {
    hud->setTargetInfo("", "");

    std::string name = "";
    MapObject* object = nullptr;

    if (mapInteraction.getChosenID().empty())
        this->openObjectInfo();

    //TODO: Improve deleting objects
    else if (mapInteraction.getChosenID() == "delete") {
        auto chosenObject = member.getChosenObject();

        if (chosenObject != nullptr && chosenObject->getType() != "cityHall") {
            for (auto tileUnder : chosenObject->getTilesUnder()) {
                if (tileUnder != nullptr) {
                    auto tilePosition = getMapCoordsFromIndex(tileUnder->getIndex());

                    tileUnder->resetColor();

                    hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tileUnder);
                }
            }

            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if  (building != nullptr) {
                member.deleteBuilding(building);
            }

            member.removeSelectedObject();
        }
    }

    else if ((object = mapInteraction.buildObject(member)) != nullptr){
        auto building = dynamic_cast<MapBuilding*>(object);

        for (auto tileUnder : *member.getChosenTiles()) {
            if (tileUnder != nullptr) {
                auto tilePosition = getMapCoordsFromIndex(tileUnder->getIndex());

                sf::Color pixelColor = (building != nullptr)
                        ? member.getColor() : sf::Color(0, 150, 0);

                hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, pixelColor);
            }
        }

        if (building != nullptr) {
            if (mapInteraction.getChosenID() == "cityHall" && member.getCityHall() == nullptr) {
                mapInteraction.setChosenObject("");
            }

            member.registerBuilding(building);
        }
    }
}

void Map::clearObjectInfo() {
    hud->setTargetInfo("", "");
}

void Map::openObjectInfo() {
    //TODO: Change the method because is pretty deprecated

    MapObject* chosenObject = player->getChosenObject();
    std::vector<MapTile*> chosenTiles = *player->getChosenTiles();

    if (chosenObject != nullptr) {
        auto building = dynamic_cast<MapBuilding*>(chosenObject);
        if (building != nullptr) {
            hud->setTargetInfo(building->getName(), building->getFullDesc(), building);
        }

        else hud->setTargetInfo(chosenObject->getType(), "");
    }

    else if (!chosenTiles.empty() && chosenTiles[0] != nullptr) {
        hud->setTargetInfo(chosenTiles[0]->getType(), "");
    }
}
