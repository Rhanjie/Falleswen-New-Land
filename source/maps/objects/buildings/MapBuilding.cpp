#include "MapBuilding.h"

#include "../../../gui/hud/Hud.h"
#include "../../../utilities/DeltaTime.h"
#include "../../../utilities/Logger.h"
#include "../../../utilities/graphics/ResourceManager.h"
#include "../people/Human.h"
#include <algorithm>

MapBuilding::MapBuilding(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {
    this->loadLuaValues(texture);

    this->owner = owner;

    if (texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();
    else maxLevel = 1;

    this->setLevel(1);
}

void MapBuilding::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapBuilding>(
            "MapBuilding", sol::constructors<>(),
            "name", sol::property(&MapBuilding::getName, &MapBuilding::setName),
            "desc", sol::readonly_property(&MapBuilding::getDesc),
            "worker", sol::readonly_property(&MapBuilding::getWorker),
            "entranceTile", sol::readonly_property(&MapBuilding::getEntranceTile),
            "furtherDesc", sol::property(&MapBuilding::getFurtherDesc, &MapBuilding::setFurtherDesc),
            "occupiedSpace", sol::property(&MapBuilding::getOccupiedSpace, &MapBuilding::setResource),
            "capacity", sol::property(&MapBuilding::getCapacity, &MapBuilding::setCapacity),
            "efficiency", sol::property(&MapBuilding::getEfficiency, &MapBuilding::setEfficiency),
            "modifyEfficiency", &MapBuilding::modifyEfficiency,

            "createWorker", &MapBuilding::createWorker,
            sol::base_classes, sol::bases<MapObject, MapRenderedObject>()

            //TODO: Register all properties and methods
    );
}

void MapBuilding::init(Hud *hud) {
    if (initFunction) {
        auto result = initFunction(*this, owner, *hud);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found init method body in lua script. Building: " + name);

    if (owner->getType() == PlayerData::PLAYER) {
        mapHandle->RevealFogPermanent(getCenterPosition(), 20);
    }
}

void MapBuilding::update(bool exactUpdate) {
    if (worker != nullptr)
        worker->update(exactUpdate);

    if (updateFunction) {
        auto result = updateFunction(*this, worker, owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found update method body in lua script. Building: " + name);

    if (exactUpdate && animation != nullptr)
        animation->play();

    //

    if (RecruitmentQueue.size() > 0)
    {
        if (GetRecruitmentCompletionPercentage() >= 1.0f)
        {
            owner->RecruitUnit(RecruitmentQueue.front(), this);
            RecruitmentQueue.erase(RecruitmentQueue.begin());
            RecruitmentStartTime = DeltaTime::GetElapsedTime();
        }
    }

    //mapHandle->RevealFog(getCenterPosition(), 10);
}

MapBuilding::~MapBuilding() {
    this->onDestroy();

    if (worker != nullptr) {
        owner->removeHuman(worker->getUniqueId());
        delete worker;
    }
}

void MapBuilding::onDestroy() {
    isDeleted = true;
    mapHandle->UpdateVisibilityGrid();

    if (onDestroyFunction) {
        auto result = onDestroyFunction(*this, owner);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found onDestroy method body in lua script. Building: " + name);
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
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[type] == sol::nil) {
        Logger::warning("Building's data from lua not found!");

        return;
    }

    sol::table data = lua[type];

    name = data.get_or<std::string>("name", "");
    desc = data.get_or<std::string>("description", "");
    hp = data.get_or("hp", 10);
    workerType = data.get_or<std::string>("workerType", "");

    //TODO: Load entrance tile's index

    initFunction        = data["init"];
    updateFunction      = data["update"];
    drawUiFunction      = data["drawUi"];
    onDestroyFunction   = data["onDestroy"];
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

float MapBuilding::getEfficiency() {
    return efficiency;
}

void MapBuilding::drawUI(Interface::UserInterface *userInterface, Hud *hud) {
    if (drawUiFunction) {
        auto result = drawUiFunction(*this, worker, owner, userInterface, hud);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    else Logger::warning("Not found drawUI method body in lua script. Building: " + name);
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

Human* MapBuilding::createWorker() {
    if (worker != nullptr) {
        owner->removeHuman(worker->getUniqueId());

        delete worker;
    }

    std::vector<MapTile*> tilesUnderSpawn;
    MapTile* spawnTile = owner->getCityHall()->getTilesUnder().front();
    tilesUnderSpawn.emplace_back(spawnTile);

    worker = new Human(workerType, uniqueId + "_" + workerType, mapHandle, this, tilesUnderSpawn, owner, 10);
    owner->addHuman(worker->getUniqueId(), worker);

    return worker;
}

Human *MapBuilding::getWorker() {
    return worker;
}

std::string MapBuilding::getFurtherDesc() {
    return furtherDesc;
}

PlayerData* MapBuilding::getOwner() {
    return owner;
}

int32_t MapBuilding::IsRemoved()
{
    int32_t result = isDeleted;
    return result;
}

void MapBuilding::Write(ByteStream* stream) const
{
    assert(0);
}

const std::string& MapBuilding::GetWorkerID() const
{
    const std::string& result = worker->getUniqueId();
    return result;
}

const std::string& MapBuilding::GetWorkerType() const
{
    return workerType;
}

void MapBuilding::SetWorkerPointer(Human* worker)
{
    assert(!this->worker);
    this->worker = worker;
}

void MapBuilding::QueueUnit(const char* type)
{
    if (RecruitmentQueue.size() == 0)
    {
        RecruitmentStartTime = DeltaTime::GetElapsedTime();
    }

    if (RecruitmentQueue.size() < 5)
    {
        RecruitmentQueue.push_back(type);
    }
}

float MapBuilding::GetRecruitmentCompletionPercentage()
{
    const float training_time = 10.0f;

    float result = (DeltaTime::GetElapsedTime() - RecruitmentStartTime) /
        training_time;
    result = std::clamp(result, 0.0f, 1.0f);
    return result;
}