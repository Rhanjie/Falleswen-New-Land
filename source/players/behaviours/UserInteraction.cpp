#include "UserInteraction.h"
#include "../../maps/Map.h"
#include "../Player.h"
#include "../../gui/hud/Hud.h"
#define M_PI 3.14159265358979323846

static int32_t iSignf(float value)
{
    int32_t result = value >= 0.0f ? 1 : -1;
    return result;
}

static double GetElapsedTime(void)
{
    double result = DeltaTime::GetElapsedTime();
    return result;
}

static float GetElapsedTimeF(void)
{
    float result = (float)GetElapsedTime();
    return result;
}

static sf::Color LerpColor(sf::Color A, sf::Color B, float t)
{
    sf::Color result(
        lerp(A.r, B.r, t),
        lerp(A.g, B.g, t),
        lerp(A.b, B.b, t),
        lerp(A.a, B.a, t));
    return result;
}

static sf::Color Blink(sf::Color A, sf::Color B, float t)
{
    sf::Color result = LerpColor(A, B, fabsf(sinf(t * M_PI)));
    return result;
}

static void DrawBrush(sf::RenderTarget* target, sf::Vector2f position, int32_t can_be_build_on)
{
    static ExTexture* BrushTexture = 0;

    if (!BrushTexture)
    {
        BrushTexture = &ResourceManager::getTexture("brush");
    }

    sf::Sprite sprite;
    sprite.setTexture(*BrushTexture);
    sprite.setPosition(position);

    if (can_be_build_on)
    {
        sprite.setColor(Blink(
            sf::Color(150, 150, 150, 70),
            sf::Color(200, 200, 200, 160),
            fmodf(GetElapsedTimeF(), 3.0f))
        );
    }
    else
    {
        sprite.setColor(sf::Color(255, 0, 0, 185));
    }

    target->draw(sprite);
}

static sf::Vector2i Get2DTileIndex(Map& map, sf::Vector2f point)
{
    sf::Vector2i result = map.getMapCoordsFromIndex(map.getTile(point, Map::WHOLE)->getIndex());

    return result;
}

static sf::Vector2i Line(sf::RenderTarget* target, int32_t count, int32_t x, int32_t y, Map& map,
    Player& player, UserInteraction* interaction, sf::Vector2i tile_index)
{
    sf::Vector2i at = tile_index;

    while (count--)
    {
        MapTile* tile = map.getTile(map.getIndexFromMapCoords(at));
        if (tile)
        {
            MapObject* object = tile->getObjectOnTile();
            int32_t canBuild = tile->getState() == MapTile::NotCollision && tile->LastTimeVisited != 0 && (object == nullptr || !object->getBuildBlock());

            if (target)
            {
                DrawBrush(target, tile->getPosition(), canBuild);
            }

            if (interaction)
            {
                std::string chosenID = interaction->getChosenID();
                int32_t isNotSameObject = object == nullptr || (object->getType() != chosenID);

                if (canBuild)
                {
                    map.setObjectOnTiledPosition(chosenID, player, at);
                }
            }
        }

        at.x += x;
        at.y += y;
    }

    return at;
}

static void Wall(sf::RenderTarget* target, sf::Vector2f from, sf::Vector2f to,
    Map& map, Player& player, UserInteraction* interaction)
{
    sf::Vector2i A = Get2DTileIndex(map, from);
    sf::Vector2i B = Get2DTileIndex(map, to);

    sf::Vector2i dir = B - A;
    sf::Vector2i sign(iSignf(dir.x), iSignf(dir.y));

    sf::Vector2i count = B - A;
    count.x = abs(count.x);
    count.y = abs(count.y);

    
    if (count.x > count.y)
    {
        Line(target, count.y + 1, 0, sign.y, map, player, interaction,
        Line(target, count.x, sign.x, 0, map, player, interaction, A));
    }
    else
    {
        Line(target, count.x + 1, sign.x, 0, map, player, interaction,
        Line(target, count.y, 0, sign.y, map, player, interaction, A));
    }
}

static void Rectangle(sf::RenderTarget* target, sf::Vector2f A, sf::Vector2f B,
    Map& map, Player& player, UserInteraction* interaction)
{
    sf::Vector2i min = Get2DTileIndex(map, A);
    sf::Vector2i max = Get2DTileIndex(map, B);

    int width = std::max(min.x, max.x) - std::min(min.x, max.x);
    int height = std::max(min.y, max.y) - std::min(min.y, max.y);
    bool isChosenSingleTile = (width == 0 && height == 0);

    for (int32_t y = std::min(min.y, max.y); y <= std::max(min.y, max.y); y++)
    {
        for (int32_t x = std::min(min.x, max.x); x <= std::max(min.x, max.x); x++)
        {
            MapTile* tile = map.getTile(map.getIndexFromMapCoords(sf::Vector2i(x, y)));
            if (tile)
            {
                MapObject* object = tile->getObjectOnTile();
                int32_t canBuild = tile->getState() == MapTile::NotCollision && tile->LastTimeVisited != 0 && (object == nullptr || !object->getBuildBlock());

                if (target)
                {
                    DrawBrush(target, tile->getPosition(), canBuild);
                }

                if (interaction)
                {
                    std::string chosenID = interaction->getChosenID();
                    int32_t isNotSameObject = object == nullptr || (object->getType() != chosenID);

                    MapBuilding* building = dynamic_cast<MapBuilding*>(object);

                    bool canRemoveBuilding = isChosenSingleTile && building != nullptr && building->getOwner() == &player;

                    if (chosenID != "delete" && isNotSameObject && canBuild)
                    {
                        map.setObjectOnTiledPosition(chosenID, player, sf::Vector2i(x, y));
                    }


                    else if (object && isNotSameObject && (canBuild || canRemoveBuilding))
                    {
                        tile->LastKnownMapObjectState = {};
                        map.removeObject(object->getUniqueId());
                    }
                }
            }
        }
    }
}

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
        position = sf::Vector2f(lowestTile->getSurfaceCenter());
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
    if (Brush == BrushType_Single)
    {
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
            if (isDone)
                SoundManager::playRelativeSound("build_up", 0.0f);

            return isDone;
        }
    }

    if (!chosenId.empty())
    {
        if (Brush == BrushType_Wall)
        {
            Wall(0, BrushCenterPosition, CursorPosition, *map, *player, this);

        }

        if (Brush == BrushType_Rectangular)
        {
            Rectangle(0, BrushCenterPosition, CursorPosition, *map, *player, this);
        }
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
    Brush = BrushType_Single;

    if (!chosenId.empty()) {
        std::string type = "single";
        std::string brush_type = "single";

        sol::state &lua = *ResourceManager::getInstance().getLuaHandle();
        if (lua[chosenId] != sol::nil) {
            sol::table data = lua[chosenId];

            if (data["textureType"] != sol::nil)
                type = data["textureType"];
            
            brush_type = data.get_or<std::string>("brushType", "single");
        }

        if (type == "multi" || type == "animation")
            chosenSprite = *ResourceManager::getMultiSprite(chosenId).getSprite(0, 0);

        else chosenSprite.setTexture(ResourceManager::getTexture(chosenId));

        if (brush_type == "single")
        {
            Brush = BrushType_Single;
        }
        else
        if (brush_type == "rectangular")
        {
            Brush = BrushType_Rectangular;
        }
        else
        if (brush_type == "wall")
        {
            Brush = BrushType_Wall;
        }
        else
        {
            Logger::error("Undefined brush type \"(" + brush_type + ")\" found in " + chosenId + ".lua");
            Logger::error("List of possible brush types: \"single\", \"rectangular\", \"wall\"");
        }

        if (id == "delete")
        {
            Brush = BrushType_Rectangular;
        }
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

void UserInteraction::HandleMouseEvent(const sf::Event& event, const sf::Vector2f& cursor_position)
{
    CursorPosition = cursor_position;
    if (event.type == sf::Event::MouseButtonPressed)
    {
        BrushCenterPosition = cursor_position;
        Dragging = true;
    }

    if (event.type == sf::Event::MouseButtonReleased)
    {
        Dragging = false;
    }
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

#include <algorithm> // min, max

void UserInteraction::RenderBrush(sf::RenderTarget& target) const
{
    Map* map = player->getMapHandle();
    switch (Brush)
    {
        case BrushType_Wall:
        {
            if (Dragging)
            {
                Wall(&target, BrushCenterPosition, CursorPosition, *map, *player, 0);
            }
        } break;

        case BrushType_Rectangular:
        {
            if (Dragging)
            {
                Rectangle(&target, BrushCenterPosition, CursorPosition, *map, *player, 0);
            }
        } break;
    }
}

sf::Sprite UserInteraction::getChosenSprite() const {
    return chosenSprite;
}

