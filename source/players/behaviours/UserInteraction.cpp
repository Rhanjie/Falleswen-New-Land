#include "UserInteraction.h"
#include "../../maps/Map.h"
#include "../Player.h"
#include "../../gui/hud/Hud.h"

UserInteraction::UserInteraction(Player* player, Map* map, Hud* hud)
    : BasicPlayerInteraction(player, map)
    , player(player)
    , hud(hud) {

    selectionShape.setFillColor(sf::Color(0, 0, 100, 100));
}

void UserInteraction::selectTileAndObjectUnderMouse(sf::Vector2f position) {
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

            if (!this->checkRequiredResources()) {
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

bool UserInteraction::interact() {
    hud->setTargetInfo("", "");

    if (chosenId.empty()) {
        this->setObjectInfo();

        return true;
    }

    else if (chosenId == "delete") {
        bool isDone = this->removeSelectedObject();
        //if  (isDone)
            //SoundManager::playRelativeSound("build_up", 0.0f);

        return isDone;
    }

    else {
        bool isDone = this->buildObject();
        if  (isDone)
            SoundManager::playRelativeSound("build_up", 0.0f);

        return isDone;
    }
}

void UserInteraction::setObjectInfo() {
    MapObject* chosenObject = player->getChosenObject();
    std::vector<MapTile*> chosenTiles = *player->getChosenTiles();

    if (chosenObject != nullptr) {
        auto building = dynamic_cast<MapBuilding*>(chosenObject);
        if  (building != nullptr) {
            if (building->getOwner() == player) {
                hud->setTargetInfo(building->getName(), building->getFullDesc(), building);
            }

            else hud->setTargetInfo(building->getName(), "");
        }

        else hud->setTargetInfo(chosenObject->getType(), "");
    }

    else if (!chosenTiles.empty() && chosenTiles[0] != nullptr) {
        hud->setTargetInfo(chosenTiles[0]->getType(), "");
    }
}

void UserInteraction::setChosenObject(const std::string& id) {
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

void UserInteraction::setSelectionMode(bool isSet) {
    selectionMode = isSet;
}

bool UserInteraction::isSelectionMode() const {
    return selectionMode;
}

bool UserInteraction::isMouseMoved() const {
    return startMousePos != secondMousePos;
}

void UserInteraction::setStartMousePosition(sf::Vector2f position) {
    startMousePos = position;
}

void UserInteraction::setSecondMousePosition(sf::Vector2f position) {
    secondMousePos = position;
}

sf::FloatRect UserInteraction::getRect() {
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

void UserInteraction::updateSelectionRect() {
    sf::Vector2f size = secondMousePos - startMousePos;

    selectionShape.setPosition(startMousePos);
    selectionShape.setSize(size);
}

void UserInteraction::renderSelectionRect(sf::RenderTarget& target) const{
    target.draw(selectionShape);
}

sf::Sprite UserInteraction::getChosenSprite() const {
    return chosenSprite;
}

