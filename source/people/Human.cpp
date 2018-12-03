#include "Human.h"
#include "../utilities/Camera.h"

Human::Human(std::string type, sf::Vector2f position)
    : animation(Animation(ResourceManager::getTexture(type))) {
    animation.loadAnimationsFromLua(type);
    sprite.setTexture(ResourceManager::getTexture(type));
    animation.addSprite(&sprite);

    sprite.setPosition(position);
    this->positionOnTile = Camera::getMapPosition(position);

    Logger::debug("Human object created!");

    //TODO: Test script
    lua.open_libraries(sol::lib::base);
    lua.script_file("assets/scripts/goToPosition.lua");
    lua["X"] = position.x;
    lua["Y"] = position.y;
}

void Human::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(sprite);
}

void Human::update() {
    animation.play();

    lua["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 5.0, DeltaTime::getDt());

    this->setPosition(sf::Vector2f(lua.get<float>("X"), lua.get<float>("Y")));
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

std::string Human::getName() {
    return name;
}

void Human::addNewTask(std::string id) {
    //vTasks.push_back()
}
