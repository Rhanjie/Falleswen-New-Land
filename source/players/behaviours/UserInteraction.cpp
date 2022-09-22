#include "UserInteraction.h"
#include "../../maps/Map.h"
#include "../Player.h"
#include "../../gui/hud/Hud.h"
#define M_PI 3.14159265358979323846

#include "../../utilities/utilities.h"
#include "../../utilities/TileIterator.h"

static BrushOperation GetBrushOPTypeFromStringID(std::string& ID)
{
    BrushOperation result = BrushOp_None;
    if (!ID.empty())
    {
        result =
            ID == "delete"  ? BrushOp_Remove  :
            ID == "flatten" ? BrushOp_Flatten :
            BrushOp_Place;
    }
    return result;
}

static int32_t iSignf(float value)
{
    int32_t result = value >= 0.0f ? 1 : -1;
    return result;
}

static double GetElapsedTime()
{
    double result = DeltaTime::GetElapsedTime();
    return result;
}

static float GetElapsedTimeF()
{
    float result = (float)GetElapsedTime();
    return result;
}

static sf::Color Blink(sf::Color A, sf::Color B, float t)
{
    sf::Color result = LerpColor(A, B, fabsf(sinf(t * M_PI)));
    return result;
}

void UserInteraction::Linear(BrushOperation op)
{
    sf::Vector2i A = FixedPosition.TileIndex;
    sf::Vector2i B = CurrentCursorPosition.TileIndex;

    sf::Vector2i dir = B - A;
    sf::Vector2i sign(iSignf(dir.x), iSignf(dir.y));

    sf::Vector2i count(abs(dir.x), abs(dir.y));

    if (count.x > count.y)
    {
        Linear(op, count.y + 1, 0, sign.y, Linear(op, count.x, sign.x, 0, A));
    }
    else
    {
        Linear(op, count.x + 1, sign.x, 0, Linear(op, count.y, 0, sign.y, A));
    }
}

sf::Vector2i UserInteraction::Linear(BrushOperation op, int32_t count, int32_t x, int32_t y, sf::Vector2i position)
{
    sf::Vector2i at = position;

    while (count--)
    {
        DoBrushOp(op, at.x, at.y);

        at.x += x;
        at.y += y;
    }

    return at;
}

void UserInteraction::Rectangular(BrushOperation op)
{
    for (TileIterator it(FixedPosition.TileIndex, CurrentCursorPosition.TileIndex);
        it.Valid;
        it.Advance())
    {
        DoBrushOp(op, it.At.x, it.At.y);
    }
}

void UserInteraction::Singular(BrushOperation op)
{
    DoBrushOp(op, FixedPosition.TileIndex.x, FixedPosition.TileIndex.y);
}

static float DistanceI32(sf::Vector2i A, sf::Vector2i B)
{
    float result = Distance((sf::Vector2f)A, (sf::Vector2f)B);
    return result;
}

void UserInteraction::Circural(BrushOperation op)
{
    int32_t range = abs((int32_t)DistanceI32(FixedPosition.TileIndex, CurrentCursorPosition.TileIndex));
    range = std::min(range, 6);

    switch(op)
    {
    case BrushOp_Flatten:
    {
        map->FlattenTerrain(FixedPosition.TileIndex, range);
    } break;

    default:
        for (TileIterator it(FixedPosition.TileIndex, range, map->getBounds());
            it.Valid;
            it.Advance())
        {
            if (it.InsideRadius())
            {
                DoBrushOp(op, it.At.x, it.At.y);
            }
        }
    }
}

void UserInteraction::DoBrushOp(BrushOperation op, int32_t x, int32_t y)
{
    assert(op != BrushOp_Flatten);
    MapTile* tile = map->GetTile(sf::Vector2i(x, y));
    if (tile)
    {
        MapObject* object = tile->getObjectOnTile();
        switch (op)
        {
        case BrushOp_Render:
        {
            sf::Color color = sf::Color(255, 0, 0, 185);
            if (tile->CanBuild())
            {
                color = Blink(sf::Color(150, 150, 150, 70),
                    sf::Color(200, 200, 200, 160), fmodf(GetElapsedTimeF(), 3.0f));
            }

            //RenderSprite(*RenderTarget, *BrushTexture, tile->getPosition(), color);
            //RenderSpriteOnTile(tile, *BrushTexture, color);

            //printf("!IMPORTANT! BrushOp_Render in UserInteraction::DoBrushOp needs to be implemeneted!!!");
        } break;
        case BrushOp_Place:
        {
            if ((object == nullptr || (object->getType() != chosenId)) &&
                tile->CanBuild())
            {
                map->setObjectOnTiledPosition(chosenId, *player, sf::Vector2i(x, y));
            }
        } break;
        case BrushOp_Remove:
        {
            //TODO: Refactor it
            /*if (Brush == BrushType_Singular) {
                this->removeSelectedObject();

                return;
            }*/

            MapBuilding* building = dynamic_cast<MapBuilding*>(object);
            bool canRemoveBuilding = (FixedPosition.TileIndex == CurrentCursorPosition.TileIndex)
                /*building && building->getType() != "cityHall" *//*&& building->getOwner() == player*/;

            if (object && (building == nullptr || canRemoveBuilding))
            {
                tile->LastKnownMapObjectState = {};
                map->removeObject(object->getUniqueId());
            }
        } break;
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

void UserInteraction::ExecuteBrushOPs(BrushOperation OP)
{
    switch (Brush)
    {
    case BrushType_Singular:
    {
        Singular(OP);
    } break;
    case BrushType_Linear:
    {
        Linear(OP);
    } break;

    case BrushType_Rectangular:
    {
        Rectangular(OP);
    } break;

    case BrushType_Circural:
    {
        Circural(OP);
    } break;
    }
}

#if 0
if (Brush == BrushType_Singular)
{
    hud->setTargetInfo("", "");

    if (chosenId.empty()) {
        this->setObjectInfo();

        return true;
    }

    else if (chosenId == "delete") {
        std::cout << "test interaction delete\n";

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
#endif

bool UserInteraction::interact() {    
#if 0
    int32_t result = true;
    if (Mode == BrushRepeatMode_Single)
    {
        const int32_t IsSingular = (FixedPosition.TileIndex == CurrentCursorPosition.TileIndex);
        BrushOperation OP = GetBrushOPTypeFromStringID(chosenId);
        if ((OP == BrushOp_None) && IsSingular)
        {
            setObjectInfo();
        }
        else
        {
            ExecuteBrushOPs(OP);
        }
    }
    return result;
#else
    if (Brush == BrushType_Singular)
    {
        hud->setTargetInfo("", "");

        if (chosenId.empty()) {
            this->setObjectInfo();

            return true;
        }

        else if (chosenId == "delete") {
            std::cout << "test interaction delete\n";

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

    int32_t result = true;

    if (Mode == BrushRepeatMode_Single)
    {
        if (!chosenId.empty())
        {
            BrushOperation op = chosenId == "delete" ? BrushOp_Remove :
                chosenId == "flatten" ? BrushOp_Flatten :
                BrushOp_Place;

            switch (Brush)
            {
            case BrushType_Linear:
            {
                Linear(op);
            } break;

            case BrushType_Rectangular:
            {
                Rectangular(op);
            } break;

            case BrushType_Circural:
            {
                Circural(op);
            } break;
            }
        }
    }
    return result;
#endif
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
    Brush = BrushType_Singular;
    Mode = BrushRepeatMode_Single;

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
            Brush = BrushType_Singular;
        }
        else
        if (brush_type == "rectangular")
        {
            Brush = BrushType_Rectangular;
        }
        else
        if (brush_type == "wall")
        {
            Brush = BrushType_Linear;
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

        if (id == "flatten")
        {
            Brush = BrushType_Circural;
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

void UserInteraction::HandleMouseEvent(const sf::Event& event, const sf::Vector2f& mousePosition)
{
    //
    {
        CurrentCursorPosition = GetBrushPosition(mousePosition);

        if (event.mouseButton.button == sf::Mouse::Left) {
            if (hud->IsUserInputAllowed())
            {
                if (event.type == sf::Event::MouseButtonPressed) {
                    FixedPosition = GetBrushPosition(mousePosition);
                    Dragging = true;
                }
            }

            if (event.type == sf::Event::MouseButtonReleased) {
                Dragging = false;
            }
        }
    }
    //

    // OPEN/CLOSE THE SELECTION
    {
        
        if ((event.type == sf::Event::MouseMoved && IsDragging)) {
            sf::Vector2f distance = mousePosition - DragStartCursorPos;
            float delta = fabsf(sqrtf(distance.x * distance.x + distance.y * distance.y));

            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && delta >= 50.0f) {
                // Open selection rectangle.
                if (getChosenID().empty() && !isSelectionMode()) {
                    setStartMousePosition(DragStartCursorPos);
                    setSecondMousePosition(DragStartCursorPos);

                    setSelectionMode(true);
                }

            }
        }
    
        if (event.type == sf::Event::MouseButtonPressed)
        {
            // Clear the selection on right click.
            if (event.mouseButton.button == sf::Mouse::Right)
            {
                setSelectionMode(false);
                setChosenObject("");
                player->clearChosenWarriors();

                player->getMapHandle()->clearObjectInfo();
            }
        }
    }
    //
 
    // HANDLE THE CURSOR ACTION
    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left)
    {
        if ((isSelectionMode() && isMouseMoved()))
        {
            player->chooseWarriorsUnderSelection(getRect());
        }
        else 
        {
            if (player->GiveOrders(mousePosition))
            {

            }
            else // "DEFAULT" INTERACTION PATH
            {
                player->interact();
            }
        }

        setSelectionMode(false);
    }
}

void UserInteraction::HandleDrag(const sf::Event& event, const sf::Vector2f& mousePosition) {
    DragEnded = false;

    if (hud->IsUserInputAllowed())
    {
        if (event.type == sf::Event::MouseButtonPressed) {
            IsDragging = 0;
            DragStart = map->getTileIndex(mousePosition);

            if (DragStart >= 0) {
                IsDragging = true;
                DragStartCursorPos = mousePosition;
            }
        }
    }

    if (event.type == sf::Event::MouseButtonReleased && IsDragging) {
        IsDragging = 0;
        DragEnd = map->getTileIndex(mousePosition);

        if (DragEnd >= 0) {
            DragEnded = true;
        }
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

void UserInteraction::RenderBrush(sf::RenderTarget& target)
{
    TileSprites.clear();

    RenderTarget = &target;
    if (!BrushTexture)
    {
        BrushTexture = &ResourceManager::getTexture("brush");
    }

    if (Dragging)
    {    
        ExecuteBrushOPs(BrushOp_Render);
    }
}

sf::Sprite UserInteraction::getChosenSprite() const {
    return chosenSprite;
}

BrushPosition UserInteraction::GetBrushPosition(sf::Vector2f at)
{
    BrushPosition result = {};
    result.At = at;

    MapTile* tile = map->getTile(result.At, Map::WHOLE);
    if (tile)
    {
        result.Valid = true;
        result.TileIndex = map->getMapCoordsFromIndex(tile->getIndex());
    }
    return result;
}

void UserInteraction::RenderSpriteOnTile(MapTile* tile, const sf::Texture& texture, sf::Color color)
{
#if 0
    sf::Sprite* sprite = &TileSprites[tile->getIndex()];
    sprite->setTexture(texture);
    sprite->setColor(color);
    sprite->setPosition(tile->getPosition());
#endif
}

sf::Sprite* UserInteraction::GetTileSprite(MapTile* tile)
{
    sf::Sprite* result = 0;
    auto it = TileSprites.find(tile->getIndex());
    if (it != TileSprites.end())
    {
        result = &it->second;
    }
    return result;
}