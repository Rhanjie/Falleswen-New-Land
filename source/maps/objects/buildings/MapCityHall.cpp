#include "MapCityHall.h"

MapCityHall::MapCityHall(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner) {
    this->loadLuaValues(texture);

    this->setInitialResources();
    furtherDesc = "";

    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapCityHall>(
            "MapCityHall", sol::constructors<>(),
            "money", sol::property(&MapCityHall::getMoney, &MapCityHall::addMoney),
            "modifyFoodConsuming", &MapCityHall::modifyFoodConsuming,
            "modifyFoodConsumingInWinter", &MapCityHall::modifyFoodConsumingInWinter
            //TODO: Register all properties and methods
    );
}

void MapCityHall::setInitialResources() {
    money = 0;

    //Building resources
    resources["wood"] = 1000;
    resources["stone"] = 1000;

    //Other resources
    resources["wheat"] = 0;
    resources["flour"] = 0;
    resources["food"] = 60;
}

void MapCityHall::update() {
    MapBuilding::update();
}

void MapCityHall::updateWork() {
    float multiplier = normalMultiplier;
    /*if(isWinter() == true)
        multiplier = winterMultiplier;*/

    if (foodClock.getElapsedTime().asSeconds() >= 10 * multiplier * (1.0f / owner->getPeople())) {
        if (this->getResource("food") > 0)
            this->addResource("food", -1);

        //else GAME OVER

        foodClock.restart();
    }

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
    if (resources.find(id) == resources.end()) {
        Logger::error("Resource with given id not found!");

        return -1;
    }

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

    if (UIButton(window, button_size, layout, "Add Money") == ButtonState::CLICKED) {
        this->addMoney(100);
    }

    UIButton(window, button_size, layout, "Button2");
    UIButton(window, button_size, layout, "Button3");
}

void MapCityHall::modifyFoodConsuming(int percent) {
    normalMultiplier += (percent / 100);

    if (normalMultiplier < 0.2)
        normalMultiplier = 0.2;
}

void MapCityHall::modifyFoodConsumingInWinter(int percent) {
    winterMultiplier += (percent / 100);

    if (winterMultiplier < 0.2)
        winterMultiplier = 0.2;
}
