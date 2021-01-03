#include "MapInteraction.h"
#include "Map.h"
#include "../players/Player.h"
#include "../gui/hud/Hud.h"

MapInteraction::MapInteraction(Player* player, Map* map, Hud* hud)
    : player(player)
    , map(map)
    , hud(hud) {

    selectionShape.setFillColor(sf::Color(0, 0, 100, 100));
}

void MapInteraction::selectTileAndObject(sf::Vector2f position) {
    MapObject* chosenObject = nullptr;

    for(auto &tile : *player->getChosenTiles()) {
        if (tile != nullptr) {
            chosenObject = player->getChosenObject();

            if (chosenObject != nullptr) {
                chosenObject->resetColor();
                chosenObject->setShadowAlpha(255);
            }

            tile->resetColor();
        }
    }

    this->setNeighboringTiles(position);
    player->setChosenObject(map->getObject(position));

    chosenObject = player->getChosenObject();

    if (chosenObject != nullptr) {
        chosenObject->saveCurrentColor();
        chosenObject->getSprite().setColor(sf::Color(100, 100, 100, 100));
        chosenObject->setShadowAlpha(80);
    }

    sf::Color color = sf::Color(255, 255, 255, 120);
    chosenSprite.setColor(sf::Color(255, 255, 255, 120));
    canBuild = true;

    for(auto &tile : *player->getChosenTiles()) {
        if (tile != nullptr) {
            tile->saveCurrentColor();

            if (!this->checkRequiredResources(map->getPlayer())) {
                chosenSprite.setColor(sf::Color(255, 0, 0, 120));
            }

            MapObject* object = tile->getObjectOnTile();
            if (tile->getBuildBlock() || (object != nullptr && object->getBuildBlock())) {
                chosenSprite.setColor(sf::Color(255, 255, 255, 0));
                tile->getSprite().setColor(sf::Color::Red);

                canBuild = false;
            }

            else tile->getSprite().setColor(sf::Color::Yellow);
        }

        else {
            canBuild = false;
        }
    }

    auto lowestTile = player->getLowestTile();
    if (!chosenId.empty() && lowestTile != nullptr) {
        position = sf::Vector2f(lowestTile->getPosition());
        position.x += Map::TILE_WIDTH / 2.0f;
        position.y += Map::TILE_HEIGHT / 2.0f;
        position.x -= ResourceManager::getTexture(chosenId).getWFrame() / 2.0f;
        position.y -= ResourceManager::getTexture(chosenId).getHFrame();

        sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
        if (lua[chosenId] != sol::nil) {
            sol::table data = lua[chosenId];

            if (data["positionDiffY"] != sol::nil)
                position.y += (int)data["positionDiffY"];

            if (data["positionDiffY"] != sol::nil)
                position.x += (int)data["positionDiffX"];
        }

        chosenSprite.setPosition(sf::Vector2f(position));
    }
}

void MapInteraction::interact() {
    hud->setTargetInfo("", "");

    if (chosenId.empty()) {
        this->setObjectInfo();
    }

    else if (chosenId == "delete") {
        this->removeSelectedObject();
    }

    else this->buildObject();
}

void MapInteraction::buildObject() {
    if (chosenId.empty())
        return;

    if (canBuild && this->checkRequiredResources(true)) {
        auto object = map->setObject(chosenId, *player);
        if  (object == nullptr)
            return;

        auto building = dynamic_cast<MapBuilding*>(object);
        if  (building == nullptr)
            return;

        if (chosenId == "cityHall" && player->getCityHall() == nullptr) {
            this->setChosenObject("");
        }

        player->registerBuilding(building);
    }
}

void MapInteraction::removeSelectedObject() {
    MapObject* chosenObject = player->getChosenObject();

    if (chosenObject != nullptr && chosenObject->getType() != "cityHall") {
        auto building = dynamic_cast<MapBuilding*>(chosenObject);
        if  (building != nullptr) {
            player->deleteBuilding(building);
        }

        for(auto &tile : chosenObject->getTilesUnder()) {
            tile->setObjectOnTile(nullptr);
        }

        std::string id = chosenObject->getUniqueId();

        map->removeObject(id);
        chosenObject = nullptr;
    }
}

void MapInteraction::setObjectInfo() {
    MapObject* chosenObject = player->getChosenObject();
    std::vector<MapTile*> chosenTiles = *player->getChosenTiles();

    if (chosenObject != nullptr) {
        auto building = dynamic_cast<MapBuilding*>(chosenObject);
        if  (building != nullptr) {
            hud->setTargetInfo(building->getName(), building->getFullDesc(), building);
        }

        else hud->setTargetInfo(chosenObject->getType(), "");
    }

    else if (!chosenTiles.empty() && chosenTiles[0] != nullptr) {
        hud->setTargetInfo(chosenTiles[0]->getType(), "");
    }
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenId = id;
    chosenSprite = sf::Sprite();

    this->updateRequiredResourcesToBuild();

    if (!chosenId.empty()) {
        std::string type = "single";

        sol::state &lua = *ResourceManager::getInstance().getLuaHandle();
        if (lua[chosenId] != sol::nil) {
            sol::table data = lua[chosenId];

            if (data["textureType"] != sol::nil)
                type = data["textureType"];
        }

        if (type == "multi" || type == "animation")
            chosenSprite = *ResourceManager::getMultiSprite(chosenId).getSprite(0, 0);

        else chosenSprite.setTexture(ResourceManager::getTexture(chosenId));
    }
}

void MapInteraction::setSelectionMode(bool isSet) {
    selectionMode = isSet;
}

bool MapInteraction::isSelectionMode() const {
    return selectionMode;
}

bool MapInteraction::isMouseMoved() const {
    return startMousePos != secondMousePos;
}

void MapInteraction::setStartMousePosition(sf::Vector2f position) {
    startMousePos = position;
}

void MapInteraction::setSecondMousePosition(sf::Vector2f position) {
    secondMousePos = position;
}

sf::FloatRect MapInteraction::getRect() {
    if (startMousePos.x > secondMousePos.x) {
        float temp = startMousePos.x;
        startMousePos.x = secondMousePos.x;
        secondMousePos.x = temp;
    }

    if (startMousePos.y > secondMousePos.y) {
        float temp = startMousePos.y;
        startMousePos.y = secondMousePos.y;
        secondMousePos.y = temp;
    }

    return sf::FloatRect(startMousePos, secondMousePos - startMousePos);
}

void MapInteraction::updateSelectionRect() {
    sf::Vector2f size = secondMousePos - startMousePos;

    selectionShape.setPosition(startMousePos);
    selectionShape.setSize(size);
}

void MapInteraction::renderSelectionRect(sf::RenderTarget& target) const{
    target.draw(selectionShape);
}

std::string MapInteraction::getChosenID() {
    return chosenId;
}

sf::Sprite MapInteraction::getChosenSprite() const {
    return chosenSprite;
}

void MapInteraction::setNeighboringTiles(sf::Vector2f position) {
    std::vector<MapTile*>& chosenTiles = *map->getPlayer()->getChosenTiles();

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

void MapInteraction::updateRequiredResourcesToBuild() {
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

bool MapInteraction::checkRequiredResources(bool canTakeIt) {
    if (player->getCityHall() == nullptr)
        return true;

    if (player->getMoney() < moneyCost)
        return false;

    if (player->getResource("wood") < woodCost ||
        player->getResource("stone") < stoneCost)
        return false;

    if (canTakeIt) {
        player->addMoney(-moneyCost);
        player->addResource("wood", -woodCost);
        player->addResource("stone", -stoneCost);
    }

    return true;
}

