#include "Human.h"
#include "../../../players/PlayerData.h"
#include "../buildings/MapBuilding.h"
#include "../../../utilities/Camera.h"
#include "../../Map.h"

Human::Human(const std::string &type, const std::string &uniqueId, Map* mapHandle,
             MapBuilding* building, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
    : MapObject(type, uniqueId, ResourceManager::getTexture(type), owner->getCityHall()->getPosition(), mapHandle, tilesUnder, false) {

    this->animation = new Animation(ResourceManager::getTexture(type));
    this->animation->loadAnimationsFromLua(type);
    this->animation->addSprite(&sprite);

    this->building = building;
    this->owner = owner;

    this->name = "John";
    //this->sprite.setColor(this->owner->getColor());

    this->positionOnTile = Camera::getMapPosition(sprite.getPosition());
    this->addNewTask(new TaskGoTo(type, this, this->building->getEntranceTile()->getCenterPosition()));

    this->setNewTileUnderFeet();
    lastTiledPosition = Camera::getMapPosition(this->getPosition());

    //TODO: Test script
    /*lua.open_libraries(sol::lib::base);
    lua.script_file("assets/scripts/goToPosition.lua");
    lua["X"] = position.x;
    lua["Y"] = position.y;*/
}

Human::~Human() {
    delete animation;
}

void Human::update() {
    if (lastTiledPosition != Camera::getMapPosition(this->getPosition()))
        this->setNewTileUnderFeet();

    if (!tasks.empty()) {
        if (tasks[0]->getStatus() != Task::UNFINISHED) {
            tasks.erase(tasks.begin());

            if (!tasks.empty())
                 tasks[0]->start();

            else this->animation->set("idle");
        }

        else tasks[0]->executeTask();
    }

    else this->animation->set("idle");

    animation->play();

    //lua["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(lua.get<float>("X"), lua.get<float>("Y")));
}

void Human::addNewTask(Task *newTask) {
    tasks.emplace_back(newTask);

    if (tasks.size() == 1)
        tasks[0]->start();
}

void Human::setAnimation(const std::string &id) {
    animation->set(id);
}

/*void Human::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition);
    positionOnTile = Camera::getMapPosition(newPosition);
}*/

void Human::move(sf::Vector2f offset) {
    // TODO fix that - it doesnt work as I expected... :)
    if (offset.x < 0) spriteScaleX = -1.f;
    else if (offset.x > 0) spriteScaleX = 1.f;

    sprite.setOrigin(12.f, 14.f);
    sprite.scale(spriteScaleX, 1.f);
    sprite.move(offset);
    positionOnTile = Camera::getMapPosition(sprite.getPosition());
}

sf::Vector2i Human::getTiledPosition() {
    return positionOnTile;
}

sf::Vector2f Human::getPosition() const {
    return sf::Vector2f(sprite.getPosition().x + sprite.getGlobalBounds().width / 2, sprite.getPosition().y + sprite.getGlobalBounds().height);
}

void Human::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition.x - sprite.getGlobalBounds().width / 2, newPosition.y - sprite.getGlobalBounds().height);
}

std::string Human::getName() {
    return name;
}

float Human::getSpeed() {
    return speed;
}

PlayerData *Human::getOwner() {
    return owner;
}

bool Human::isIdle() {
    return tasks.empty();
}

std::vector<Task *> &Human::getTaskList() {
    return tasks;
}

void Human::setNewTileUnderFeet() {
    unsigned int index = mapHandle->getTileIndex(this->getPosition());
    MapTile* tile = mapHandle->getTile(index);

    if (tile != nullptr) {
        this->tilesUnder.clear();
        this->tilesUnder.emplace_back(tile);

        //tile->getSprite().setColor(sf::Color::Red);

        lastTiledPosition = Camera::getMapPosition(this->getPosition());
    }

    else this->setPosition(tilesUnder[0]->getPosition());
}
