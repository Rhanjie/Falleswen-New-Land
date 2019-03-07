#include "MapCityHall.h"

MapCityHall::MapCityHall(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner) {
    this->loadLuaValues(texture);

    this->setInitialResources();
    furtherDesc = "\n\nPeople: " + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()) +
                    "\nWood: "   + std::to_string(resources["wood"]) +
                    "\nStone: "  + std::to_string(resources["stone"]) +
                    "\nFood: "   + std::to_string(resources["food"]);
}

void MapCityHall::setInitialResources() {
    money = 1000;

    //Building resources
    resources["wood"] = 1000;
    resources["stone"] = 1000;

    //Other resources
    resources["wheat"] = 0;
    resources["flour"] = 0;
    resources["food"] = 20;
}

void MapCityHall::update() {
    MapBuilding::update();
}


void MapCityHall::updateWork() {
    furtherDesc = "\n\nPeople: " + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()) +
                  "\nWood: "   + std::to_string(resources["wood"]) +
                  "\nStone: "  + std::to_string(resources["stone"]) +
                  "\nFood: "   + std::to_string(resources["food"]);

    if (clock.getElapsedTime().asSeconds() >= 1) {
        if(owner->getPeople() < owner->getMaxPeople()) {
            owner->addPeople(1);

            clock.restart();
        }
    }
}

void MapCityHall::updatePlayer() {
    owner->addMaxPeople(5);
}

int MapCityHall::getResource(const std::string& id) {
    return resources[id];
}

void MapCityHall::addResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] += amount;
}

void MapCityHall::setResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] = amount;
}

void MapCityHall::addMoney(int money) {
    this->money += money;
}

int MapCityHall::getMoney() {
    return money;
}

void MapCityHall::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}


void MapCityHall::DrawUI(UIWindow *window, UILayout *layout) {
    sf::Vector2f button_size = vec2(150.0f, 25.0f);
    layout->at.x = UIWindowGetCenter(window, button_size, layout->at.y).left;

    if (UIButton(window, button_size, layout, "Add Money")) {
        this->addMoney(100);
    }

    UIButton(window, button_size, layout, "Button2");
    UIButton(window, button_size, layout, "Button3");
}