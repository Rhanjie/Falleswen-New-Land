#include "Human.h"
#include "../../players/PlayerData.h"
#include "../objects/buildings/MapBuilding.h"
#include "../../utilities/Camera.h"
#include "../Map.h"

Human::Human(std::string type, MapBuilding* building, PlayerData* owner)
    : MapRenderedObject(type, ResourceManager::getTexture(type), owner->getCityHall()->getPosition()) {

    this->animation = new Animation(ResourceManager::getTexture(type));
    this->animation->loadAnimationsFromLua(type);
    this->animation->addSprite(&sprite);

    this->building = building;
    this->owner = owner;

    this->positionOnTile = Camera::getMapPosition(sprite.getPosition());
    this->addNewTask(new TaskGoTo(type, this, this->building->getCenterPosition()));

    //this->sprite.setColor(this->owner->getColor());

    //TODO: Test script
    /*lua.open_libraries(sol::lib::base);
    lua.script_file("assets/scripts/goToPosition.lua");
    lua["X"] = position.x;
    lua["Y"] = position.y;*/
}

Human::~Human() {
    delete animation;
    //delete building;
    delete owner;

    /*for (auto &task : tasks)
        delete task;
    tasks.clear();*/

    Logger::info("Human deleted!");
}

void Human::update() {
    if (!tasks.empty()) {
        if (tasks[0]->isFinished()) {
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