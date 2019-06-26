#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {
    this->loadLuaValues(texture);

    this->owner = owner;

    if (texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();
    else maxLevel = 1;

    this->setLevel(1);
    this->registerForLua();
}

void MapBuilding::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapBuilding>(
            "MapBuilding", sol::constructors<>(),
            "name", sol::property(&MapBuilding::getName, &MapBuilding::setName),
            "desc", sol::readonly_property(&MapBuilding::getDesc),
            "getEntranceTile", sol::readonly_property(&MapBuilding::getEntranceTile),
            "furtherDesc", sol::writeonly_property(&MapBuilding::setFurtherDesc),
            "occupiedSpace", sol::property(&MapBuilding::getOccupiedSpace, &MapBuilding::setResource),
            "capacity", sol::property(&MapBuilding::getCapacity, &MapBuilding::setCapacity),

            "createWorker", &MapBuilding::createWorker

            //TODO: Register all properties and methods
    );

    lua->new_usertype<Human>(
            "Human", sol::constructors<>(),
            "name", sol::readonly_property(&Human::getName),
            "currentTask", sol::readonly_property(&Human::getCurrentTask),
            "isIdle", sol::readonly_property(&Human::isIdle),
            "isWaiting", sol::readonly_property(&Human::isWaiting),

            "defineTask", &Human::defineTask,
            "changeTask", &Human::changeTask,
            "resetCurrentTask", &Human::resetCurrentTask,
            "finishCurrentTask", &Human::finishCurrentTask

            //TODO: Register all properties and methods
    );

    lua->new_usertype<TaskGoTo>( //const std::string &id, Human *executor, const std::string& targetId, unsigned int range, const std::string& animationId
            "TaskGoTo", sol::constructors<TaskGoTo(const std::string&, Human*, const std::string&, unsigned int, const std::string&)>()
            //TODO: Register all properties and methods
    );
}

void MapBuilding::init() {
    if (initFunction) {
        auto result = initFunction(*this, worker, owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found method body in lua script");
}

void MapBuilding::update() {
    MapObject::update();

    if (worker != nullptr)
        worker->update();

    if (updateFunction) {
        auto result = updateFunction(*this, worker, owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found method body in lua script");
}

MapBuilding::~MapBuilding() {
    this->onDestroy();

    if (worker != nullptr) {
        owner->removeHuman(worker->getUniqueId());
        delete worker;
    }
}

void MapBuilding::onDestroy() {
    if (onDestroyFunction) {
        auto result = onDestroyFunction(owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found method body in lua script");
}

std::string MapBuilding::getName() {
    return name;
}

std::string MapBuilding::getDesc() {
    return desc + furtherDesc;
}

std::string MapBuilding::getFullDesc() {
    return desc + furtherDesc;
}

int MapBuilding::getHp() {
    return hp;
}

void MapBuilding::loadLuaValues(const ExTexture &texture) {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    sol::table data = (*lua)["buildings"][type];

    if (data["name"] != sol::nil)
        name = data["name"];

    if (data["description"] != sol::nil)
        desc = data["description"];

    if (data["hp"] != sol::nil)
        hp = data["hp"];

    if (data["workerType"] != sol::nil)
        workerType = data["workerType"];

    //TODO: Load entrance tile's index

    if (data["init"] != sol::nil)
        initFunction = data["init"];

    if (data["update"] != sol::nil)
        updateFunction = data["update"];

    if (data["drawUi"] != sol::nil)
        drawUiFunction = data["drawUi"];

    if (data["onDestroy"] != sol::nil)
        onDestroyFunction = data["onDestroy"];
}

MapTile *MapBuilding::getEntranceTile() {
    return tilesUnder[tilesUnder.size() - 1];
}

void MapBuilding::setEfficiency(float multiplier) {
    this->efficiency = multiplier;

    if (efficiency < 0.2)
        efficiency = 0.2;

    if (worker != nullptr) {
        for (auto& [id, task] : worker->getTasks()) {
            task->setMultiplier(efficiency);
        }
    }
}

void MapBuilding::modifyEfficiency(float multiplier) {
    efficiency += multiplier;

    if (efficiency < 0.2)
        efficiency = 0.2;

    if (worker != nullptr) {
        for (auto& [id, task] : worker->getTasks()) {
            task->setMultiplier(efficiency);
        }
    }
}

void MapBuilding::DrawUI(UIWindow *window, UILayout *layout) {
    if (drawUiFunction) {
        auto result = drawUiFunction(owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found method body in lua script");
}

void MapBuilding::setFurtherDesc(const std::string &text) {
    this->furtherDesc = text;
}

int MapBuilding::getOccupiedSpace() {
    return occupiedSpace;
}

void MapBuilding::setResource(int amount) {
    occupiedSpace = amount;
}

int MapBuilding::getCapacity() {
    return capacity;
}

void MapBuilding::setCapacity(int capacity) {
    this->capacity = capacity;
}

void MapBuilding::setName(const std::string& name) {
    this->name = name;
}

void MapBuilding::createWorker() {
    if (worker != nullptr) {
        owner->removeHuman(worker->getUniqueId());
        delete worker;
    }

    worker = new Human(workerType, uniqueId + "_" + workerType, mapHandle, this, tilesUnder, owner);
    owner->addHuman(worker->getUniqueId(), worker);
}
