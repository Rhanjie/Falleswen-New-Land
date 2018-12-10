#include "Human.h"
#include "../utilities/Camera.h"

Human::Human(std::string type, sf::Vector2f position)
    : animation(Animation(ResourceManager::getTexture(type))) {
    animation.loadAnimationsFromLua(type);
    sprite.setTexture(ResourceManager::getTexture(type));
    animation.addSprite(&sprite);

    sprite.setPosition(position);
    this->positionOnTile = Camera::getMapPosition(position);

    this->addNewTask("goto", sf::Vector2f(400, 200));
    this->addNewTask("goto", sf::Vector2f(200, 300));

    Logger::debug("Human object created!");

    //TODO: Test script
    /*lua.open_libraries(sol::lib::base);
    lua.script_file("assets/scripts/goToPosition.lua");
    lua["X"] = position.x;
    lua["Y"] = position.y;*/
}

void Human::update() {
    animation.play();

    if(!tasks.empty()) {
        if (tasks[0]->isFinished()) {
            tasks.erase(tasks.begin());
            Logger::debug("Task finished!");
        }

        else tasks[0]->executeTask();
    }

    //lua["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(lua.get<float>("X"), lua.get<float>("Y")));
}

void Human::addNewTask(std::string id, sf::Vector2f newPosition) {
    //TODO: Load script from lua
    //vTasks.emplace_back("goToPosition");

    if (id == "goto") {
        tasks.push_back(new TaskGoTo(id, this, newPosition));
    }
}

void Human::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(sprite);
}

sf::Vector2f Human::getPosition() {
    return sprite.getPosition();
}

sf::Vector2i Human::getTiledPosition() {
    return positionOnTile;
}

void Human::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition);
    positionOnTile = Camera::getMapPosition(newPosition);
}

void Human::move(sf::Vector2f offset) {
    sprite.move(offset);
    positionOnTile = Camera::getMapPosition(sprite.getPosition());
}

std::string Human::getName() {
    return name;
}

float Human::getSpeed() {
    return speed;
}