#include "BasicPlayerInteraction.h"
#include "../../maps/Map.h"
#include "../PlayerData.h"
#include "../../gui/hud/Hud.h"

BasicPlayerInteraction::BasicPlayerInteraction(PlayerData* owner, Map* map)
    : owner(owner)
    , map(map) {
}

void BasicPlayerInteraction::selectTileAndObject(sf::Vector2f position) {
    MapObject* chosenObject = nullptr;

    for(auto &tile : *owner->getChosenTiles()) {
        if (tile != nullptr) {
            chosenObject = owner->getChosenObject();
        }
    }

    this->setNeighboringTiles(position);
    owner->setChosenObject(map->getObject(position));

    chosenObject = owner->getChosenObject();

    canBuild = true;

    for(auto &tile : *owner->getChosenTiles()) {
        if (tile != nullptr) {
            if (!this->checkRequiredResources()) {
                canBuild = false;
            }

            MapObject* object = tile->getObjectOnTile();
            if (tile->getBuildBlock() || (object != nullptr && object->getBuildBlock())) {
                canBuild = false;
            }
        }

        else {
            canBuild = false;
        }
    }
}

void BasicPlayerInteraction::interact() {
    if (chosenId == "delete") {
        this->removeSelectedObject();
    }

    else this->buildObject();
}

void BasicPlayerInteraction::buildObject() {
    if (chosenId.empty())
        return;

    if (canBuild && this->checkRequiredResources()) {
        auto object = map->setObject(chosenId, *owner);
        if  (object == nullptr)
            return;

        auto building = dynamic_cast<MapBuilding*>(object);
        if  (building == nullptr)
            return;

        this->takeRequiredResources();

        if (chosenId == "cityHall" && owner->getCityHall() == nullptr) {
            this->setChosenObject("");
        }

        owner->registerBuilding(building);
    }
}

void BasicPlayerInteraction::removeSelectedObject() {
    MapObject* chosenObject = owner->getChosenObject();

    if (chosenObject != nullptr && chosenObject->getType() != "cityHall") {
        auto building = dynamic_cast<MapBuilding*>(chosenObject);
        if  (building != nullptr) {
            owner->deleteBuilding(building);
        }

        for(auto &tile : chosenObject->getTilesUnder()) {
            tile->setObjectOnTile(nullptr);
        }

        std::string id = chosenObject->getUniqueId();

        map->removeObject(id);
        chosenObject = nullptr;
    }
}

void BasicPlayerInteraction::setChosenObject(const std::string& id) {
    chosenId = id;

    this->updateRequiredResourcesToBuild();
}

std::string BasicPlayerInteraction::getChosenID() {
    return chosenId;
}

void BasicPlayerInteraction::setNeighboringTiles(sf::Vector2f position) {
    std::vector<MapTile*>& chosenTiles = *owner->getChosenTiles();

    chosenTiles.clear();

    int tiledWidth = 1;
    int tiledHeight = 1;

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[chosenId] != sol::nil) {
        sol::table data = lua[chosenId];

        if (data["tileWidth"] != sol::nil)
            tiledWidth = (int)data["tileWidth"];

        if (data["tileHeight"] != sol::nil)
            tiledHeight = (int)data["tileHeight"];
    }

    //Or (ceil(WH / 2.0f) - 1)

    MapTile* firstTile = map->getTile(position, Map::WHOLE);
    chosenTiles.emplace_back(firstTile);

    if (firstTile == nullptr)
        return;

    unsigned int index = firstTile->getIndex();
    unsigned int newIndex = 0;
    sf::Vector2i newPosition;

    //TODO: Add it
    double centeringX = floor(tiledWidth  / 2.0f);
    double centeringY = floor(tiledHeight / 2.0f);
    for(int y = 0; y < tiledHeight; y++) {
        for(int x = 0; x < tiledWidth; x++) {
            if (x == 0 && y == 0)
                continue;

            newPosition = map->getMapCoordsFromIndex(index);
            newPosition.x += x;
            newPosition.y += y;

            newIndex = map->getIndexFromMapCoords(newPosition);
            MapTile* nextTile = map->getTile(newIndex);

            if (nextTile == nullptr)
                return;

            if (find(chosenTiles.begin(), chosenTiles.end(), nextTile) == chosenTiles.end()) {
                chosenTiles.emplace_back(nextTile);
            }
        }
    }
}

void BasicPlayerInteraction::updateRequiredResourcesToBuild() {
    moneyCost = 0;
    woodCost  = 0;
    stoneCost = 0;

    sol::state* lua = ResourceManager::getInstance().getLuaHandle();

    if (chosenId.empty() || (*lua)[chosenId] == sol::nil)
        return;

    sol::table data = (*lua)[chosenId];

    if (data["moneyCost"] != sol::nil)
        moneyCost = (int)data["moneyCost"];

    if (data["woodCost"] != sol::nil)
        woodCost = (int)data["woodCost"];

    if (data["stoneCost"] != sol::nil)
        stoneCost = (int)data["stoneCost"];
}

bool BasicPlayerInteraction::checkRequiredResources() {
    if (owner->getCityHall() == nullptr)
        return true;

    if (owner->getMoney() < moneyCost)
        return false;

    if (owner->getResource("wood") < woodCost ||
        owner->getResource("stone") < stoneCost)
        return false;

    return true;
}

void BasicPlayerInteraction::takeRequiredResources() {
    owner->addMoney(-moneyCost);
    owner->addResource("wood", -woodCost);
    owner->addResource("stone", -stoneCost);
}