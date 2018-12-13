#include "Human.h"
#include "../../players/PlayerData.h"
#include "../objects/buildings/MapBuilding.h"
#include "../../utilities/Camera.h"

Human::Human(std::string type, MapBuilding* building, PlayerData* owner)
    : MapRenderedObject(type, ResourceManager::getTexture(type), owner->getCityHall()->getPosition()) {

    this->animation = new Animation(ResourceManager::getTexture(type));
    this->animation->loadAnimationsFromLua(type);
    this->animation->addSprite(&sprite);

    this->building = building;
    this->owner = owner;

    this->positionOnTile = Camera::getMapPosition(sprite.getPosition());
    this->addNewTask("goto", this->building->getPosition());

    //this->animation->set("walk");
    //this->sprite.setColor(this->owner->getColor());

    //TODO: Test script
    /*lua.open_libraries(sol::lib::base);
    lua.script_file("assets/scripts/goToPosition.lua");
    lua["X"] = position.x;
    lua["Y"] = position.y;*/
}

void Human::update() {
    animation->play();

    if(!tasks.empty()) {
        if (tasks[0]->isFinished())
            tasks.erase(tasks.begin());

        else tasks[0]->executeTask();
    }

    else this->animation->set("idle");

    //lua["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(lua.get<float>("X"), lua.get<float>("Y")));
}

void Human::addNewTask(std::string id, sf::Vector2f newPosition) {
    //TODO: Load script from lua
    //vTasks.emplace_back(id);

    if (id == "goto") {
        tasks.push_back(new TaskGoTo(id, this, newPosition));
    }
}

void Human::setAnimation(const std::string &id) {
    animation->set(id);
}

/*void Human::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition);
    positionOnTile = Camera::getMapPosition(newPosition);
}*/

void Human::move(sf::Vector2f offset) {
    sprite.move(offset);
    positionOnTile = Camera::getMapPosition(sprite.getPosition());
}

sf::Vector2i Human::getTiledPosition() {
    return positionOnTile;
}

std::string Human::getName() {
    return name;
}

float Human::getSpeed() {
    return speed;
}