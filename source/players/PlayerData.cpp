#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"
#include "../gui/hud/Hud.h"
#include "../utilities/Logger.h"
#include "../utilities/graphics/ResourceManager.h"
#include "../utilities/SoundManager.h"
#include "../maps/Map.h"
#include "../maps/objects/people/tasks/TaskGoTo.h"
#include "../maps/objects/people/tasks/TaskGather.h"
#include "../utilities/pathfinding/PathfindingMediator.h"
#include "../utilities/Extensions.h"
#include <iostream>
#include <iterator>

PlayerData::PlayerData(sf::Color color, int money, Map* mapHandle, Hud *hudHandle, Type type) {
    this->color = color;
    this->mapHandle = mapHandle;
    this->type = type;
    this->hudHandle = hudHandle;

    this->setInitialResources();

    chosenTiles.clear();
    chosenObject = nullptr;
}

void PlayerData::registerForLua() {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    lua.new_usertype<PlayerData>(
            "PlayerData", sol::constructors<PlayerData(sf::Color, int, Map*, Hud*, Type type)>(),
            "money", sol::readonly_property(&PlayerData::getMoney),
            "people", sol::readonly_property(&PlayerData::getPeople),
            "maxPeople", sol::readonly_property(&PlayerData::getMaxPeople),
            "foodMultiplier", sol::readonly_property(&PlayerData::getFoodConsuming),
            "cityHall", sol::readonly_property(&PlayerData::getCityHall),
            //"messageLog", sol::readonly_property(&PlayerData::getMessageLog),

            "addBasicBuildings", &PlayerData::addBasicBuildings,
            "addNewBuilding", &PlayerData::addNewBuilding,

            "levelUpBuildings", &PlayerData::levelUpBuildings,
            "addWarrior", &PlayerData::addWarrior,

            "getResource", &PlayerData::getResource,
            "addResource", &PlayerData::addResource,
            "setResource", &PlayerData::setResource,

            "updateEfficiency", &PlayerData::updateEfficiency,
            "addMoney", &PlayerData::addMoney,
            "addPeople", &PlayerData::addPeople,
            "addMaxPeople", &PlayerData::addMaxPeople,
            "recruitVillager", & PlayerData::RecruitVillager,
            "modifyFoodConsuming", &PlayerData::modifyFoodConsuming,
            "modifyFoodConsumingInWinter", &PlayerData::modifyFoodConsumingInWinter
            //TODO: Register all properties and methods
    );

    //TODO: Problem with message arguments
    //lua.set_function("pushMessage", [](MessageLog& messageLog, std::string format, sol::variadic_args args) {
    //    messageLog.pushMessage(format.c_str(), sol::as_args(args));
    //});
}

void PlayerData::setInitialResources() {
    money = 0;

    //Building resources
    resources["wood"] = 10000;
    resources["stone"] = 10000;

    //Other resources
    resources["wheat"] = 10000;
    resources["flour"] = 10000;
    resources["food"] = 10000;

    maxPeople = 0;
}

void PlayerData::interact() {

}

void PlayerData::update() {
    for(auto const& buildingStr : Buildings) {
        MapObject* building = mapHandle->getObject(buildingStr);
        if (building)
        {
            building->update(true);
        }

        //TODO: Delete it when will be fixed
        else Logger::error("Building is null! Report it to RhAnjiE");
    }

    for (auto const& [id, warrior] : warriors) {
        if(warrior != nullptr) {
            warrior->update(true);
        }

        //TODO: Delete it when will be fixed
        else Logger::error("Warrior is null! Report it to RhAnjiE");
    }
}

void PlayerData::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    /*for(auto human : humans)
        target.draw(*human);*/
}

void PlayerData::registerBuilding(MapBuilding* building) {
    bool success = false;

    if (building->getType() == "cityHall" && cityHall == nullptr) {
        cityHall = building;
        success = true;
    }

    else if (building->getType() != "cityHall" && cityHall != nullptr)
        success = true;


    if (success) {
        building->init(hudHandle);
        Buildings.emplace_back(building->getUniqueId());

        std::string type = building->getType();
        if (buildingsData.find(type) != buildingsData.end()) {
            building->setLevel(buildingsData[type].level);
            building->setEfficiency(buildingsData[type].efficiency);
        }

        //SoundManager::playRelativeSound("build_up", 0.0f);
    }
}

void PlayerData::deleteBuilding(MapBuilding *building) {
    for (int i = 0; i < Buildings.size(); i++) {
        if (Buildings[i] == building->getUniqueId()) {
            Buildings.erase(Buildings.begin() + i);

            return;
        }
    }
}

void PlayerData::addHuman(const std::string& id, Human* human) {
    humans[id] = human;
}

void PlayerData::removeHuman(const std::string& id) {
    if (humans.find(id) != humans.end())
        humans.erase(id);
}

void PlayerData::addWarrior(const std::string& type, MapBuilding* building)
{
    addWarriorID(type, building, type + "_" + std::to_string(counter++));
}

void PlayerData::addWarriorID(const std::string& type, MapBuilding* building, const std::string& uniqueId) {
    //if (RecruitUnit(10))
    {
        std::vector<MapTile*> tilesUnderSpawn;

        if (cityHall == nullptr)
            return;

        MapTile* cityHallTile = cityHall->getTilesUnder().front();

        auto coords = mapHandle->getMapCoordsFromIndex(cityHallTile->getIndex());
        coords.x += (rand() & 30) - 15;
        coords.y += (rand() & 30) - 5;

        auto spawnTile = mapHandle->getTile(mapHandle->getIndexFromMapCoords(coords));

        tilesUnderSpawn.emplace_back(spawnTile);

        auto executor = new Human(type, uniqueId, mapHandle, building, tilesUnderSpawn, this, 40);
        if (building != nullptr) {
            //this->registerBasicTasks(unit, building->getLowestTile()->getIndex());

            auto marchOrder = new TaskGoTo("marchOrder", executor, building->getLowestTile()->getIndex(), true, "walk");

            marchOrder->setBehaviourIfSuccess([executor]() {
                executor->finishCurrentTask();
            });

            marchOrder->setBehaviourIfFail([executor]() {
                executor->finishCurrentTask();

                executor->changeTask("marchOrder");
            });

            executor->defineTaskGoTo("marchOrder", *marchOrder);
            //executor->changeTask("marchOrder");

            //TODO: Add attack task
            std::vector<std::string> targets;
            targets.emplace_back("cityHall");
            auto attackOrder = new TaskGather("attackOrder", executor, targets, 0.4f, false, "attack");

            marchOrder->setBehaviourIfSuccess([executor]() {
                executor->finishCurrentTask();
            });

            marchOrder->setBehaviourIfFail([executor]() {
                executor->finishCurrentTask();

                executor->changeTask("marchOrder");
            });

            executor->defineTaskGather("attackOrder", *attackOrder);
        }

        warriors[uniqueId] = executor;
    }
}

void PlayerData::registerBasicTasks(Human* executor, int index) {
    auto marchOrder = new TaskGoTo("marchOrder", executor, index, true, "walk");

    marchOrder->setBehaviourIfSuccess([executor]() {
        executor->finishCurrentTask();
    });

    marchOrder->setBehaviourIfFail([executor]() {
        executor->finishCurrentTask();

        executor->changeTask("marchOrder");
    });

    executor->defineTaskGoTo("marchOrder", *marchOrder);
    executor->changeTask("marchOrder");

    //TODO: Add attack task
    std::vector<std::string> targets;
    targets.emplace_back("cityHall");
    auto attackOrder = new TaskGather("attackOrder", executor, targets, 0.4f, false, "attack");

    marchOrder->setBehaviourIfSuccess([executor]() {
        executor->finishCurrentTask();
    });

    marchOrder->setBehaviourIfFail([executor]() {
        executor->finishCurrentTask();

        executor->changeTask("marchOrder");
    });

    executor->defineTaskGather("attackOrder", *attackOrder);
}

void PlayerData::addMoney(int money) {
    this->money += money;
}

void PlayerData::addPeople(int people) {
    this->people += people;
}

void PlayerData::addMaxPeople(int people) {
    this->maxPeople += people;
}

int32_t PlayerData::RecruitUnit(int32_t required_food)
{
    int32_t result = 0;

    int32_t count = 1;
    if (getTotalPopulation() + count <= maxPeople)
    {
        if (getResource("food") - required_food > 0)
        {
            result = true;
            addResource("food", -required_food);
        }
        else
        {
            hudHandle->PushMessage("Insufficient amount of food!");
        }
    }
    else
    {
        hudHandle->PushMessage("Population limit reached!");
    }
    return result;
}

int32_t PlayerData::RecruitVillager()
{
    int32_t result = RecruitUnit(10);
    if(result)
    {
        this->people += 1;
    }
    return result;
}

sf::Color PlayerData::getColor() {
    return color;
}

int PlayerData::getMoney() const {
    return money;
}

int PlayerData::getPeople() const {
    return people;
}

int PlayerData::getTotalPopulation() const
{
    int32_t result = getPeople() + humans.size() + warriors.size();
    return result;
}

int PlayerData::getMaxPeople() const {
    return maxPeople;
}

PlayerData::Type PlayerData::getType() const {
    return type;
}

int PlayerData::getResource(const std::string& id) {
    if (resources.find(id) == resources.end()) {
        Logger::error("Resource with given id (" + id + ") not found!");

        return -1;
    }

    return resources[id];
}

void PlayerData::addResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] += amount;
}

void PlayerData::setResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] = amount;
}

MapBuilding* PlayerData::getCityHall() {
    return cityHall;
}

Map *PlayerData::getMapHandle() {
    return mapHandle;
}

void PlayerData::reset() {
    /*for (const auto& warrior : warriors) {
        delete warrior.second;
    }*/

    Buildings.clear();
    humans.clear();

    chosenWarriors.clear();
    warriors.clear();

    buildingsData.clear();
    cityHall = nullptr;

    chosenTiles.clear();
    chosenObject = nullptr;
}

bool PlayerData::giveGoToOrder(MapTile *targetTile) {
    if (targetTile == nullptr) {
        return false;
    }

    MapObject* object = targetTile->getObjectOnTile();
    if (object != nullptr && object->getMovingBlock()) {
        return false;
    }

    if (warriors.empty()) {
        return false;
    }

    chosenWarriors = warriors;

    const int maxSounds = 5;
    int currentSounds = 0;

    auto firstWarrior = chosenWarriors.begin();
    std::advance(firstWarrior, 0);

    auto startTile = firstWarrior->second->getLowestTile();

    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    auto pathRequest = TaskGoTo::generatePathRequest(startTile, targetTile,
                                                     chosenWarriors.size(), true, "Dijkstra");
    auto requestGUID = mediator->handlePathRequest(pathRequest, *mapHandle, true);

    for (auto const& [id, warrior] : chosenWarriors) {
        auto task = warrior->getTask("marchOrder");
        auto marchTask = std::static_pointer_cast<TaskGoTo>(task);

        MapTile* newTile;
        sf::Vector2f randomizePosition;

        do {
            randomizePosition = targetTile->getCenterPosition();
            float power = 500.0f + chosenWarriors.size() * 100.0f;
            float offset = (float)randInt(-power, power) / 100.0f;

            randomizePosition.x += offset;

            power = 500.0f + chosenWarriors.size() * 50.0f;
            offset = (float)randInt(-power, power) / 100.0f;
            randomizePosition.y += offset;

            newTile = mapHandle->getTile(randomizePosition, Map::CheckType::WHOLE);
            if (newTile != nullptr) {
                object = newTile->getObjectOnTile();
            }
        } while(newTile == nullptr || (object != nullptr && object->getMovingBlock()));

        if (marchTask == nullptr) {
            std::cout << "Match task is null!\n";

            return false;
        }

        marchTask->setExistingPathRequest(requestGUID, true);
        marchTask->setPosition(randomizePosition, true);

        auto executor = warrior;
        marchTask->setBehaviourIfSuccess([executor]() {
            executor->finishCurrentTask();
        });

        warrior->changeTask("marchOrder");
        warrior->update(false);

        if (currentSounds < maxSounds) {
            float delay = (float) (randInt(0, 2)) / 10.0f;

            SoundManager::playRelativeSound("warrior_go_1", delay);
            currentSounds += 1;
        }
    }

    return true;
}

bool PlayerData::giveAttackOrder(MapBuilding* building) {
    if (building == nullptr) {
        return false;
    }

    if (chosenWarriors.empty()) {
        return false;
    }

    for (auto const& [id, warrior] : chosenWarriors) {
        MapTile* tile = building->getLowestTile();

        warrior->finishCurrentTask();

        auto task = warrior->getTask("marchOrder");
        auto marchTask = std::static_pointer_cast<TaskGoTo>(task);

        marchTask->setTarget(building, false);

        //Needed
        auto executor = warrior;

        marchTask->setBehaviourIfSuccess([executor]() {
            executor->finishCurrentTask();

            executor->changeTask("attackOrder");
        });

        const int maxSounds = 5;
        int currentSounds = 0;

        warrior->changeTask("marchOrder");

        if (currentSounds < maxSounds) {
            float delay = (float) (randInt(0, 2)) / 10.0f;

            SoundManager::playRelativeSound("warrior_2", delay);
            currentSounds += 1;
        }
    }

    return true;
}

void PlayerData::levelUpBuildings(const std::string &type) {
    if (type.empty()) {
        for(auto& [id, data] : buildingsData) {
            data.level++;
        }
    }

    else if (buildingsData.find(type) != buildingsData.end()) {
        buildingsData[type].level++;
    }

    for (auto& buildingStr : Buildings) {
        MapObject* building = mapHandle->getObject(buildingStr);
        if (building)
        {
            if (type.empty() || building->getType() == type) {
                building->levelUp();
            }
        }
    }
}

void PlayerData::updateEfficiency(const std::string &type, int value) {
    if (buildingsData.find(type) != buildingsData.end()) {
        buildingsData[type].efficiency -= ((float)value / 100);
    }

    for (auto& buildingStr : Buildings) {
        MapObject* object = mapHandle->getObject(buildingStr);
        if (object)
        {
            // NOTE(Arc) IMPORTANT
            // I think all map objects here are guaranteed to be
            // map buildings as well, so this should be safe. Otherwise consider using
            // reinterpret_cast (which may potentially be slower??), or adding a way
            // to check if a map object is a building from the base class.

            MapBuilding* building = (MapBuilding*)(object);
            if (type.empty() || type == building->getType()) {
                building->modifyEfficiency(-((float)value / 100));
            }
        }
    }
}

void PlayerData::modifyFoodConsuming(int percent) {
    normalMultiplier += (percent / 100);

    if (normalMultiplier < 0.2)
        normalMultiplier = 0.2;
}

void PlayerData::modifyFoodConsumingInWinter(int percent) {
    winterMultiplier += (percent / 100);

    if (winterMultiplier < 0.2)
        winterMultiplier = 0.2;
}

float PlayerData::getFoodConsuming() {
    return normalMultiplier;
}

MapTile* PlayerData::getLowestTile() {
    if (chosenTiles.empty())
        return nullptr;

    return chosenTiles.back();
}

std::vector<MapTile*> *PlayerData::getChosenTiles() {
    return &chosenTiles;
}

MapObject *PlayerData::getChosenObject() {
    return chosenObject;
}

void PlayerData::setChosenObject(MapObject *object) {
    chosenObject = object;
}

void PlayerData::addBasicBuildings() {
    //TODO: Remove some building after tests
    this->addNewBuilding("house");
    this->addNewBuilding("woodCamp");
    this->addNewBuilding("barracks");
    this->addNewBuilding("fruitpickerCamp");
    this->addNewBuilding("farm");
    this->addNewBuilding("farmland");

    this->addNewBuilding("wall");
    this->addNewBuilding("wallR");
    this->addNewBuilding("wallCornerDown");
    this->addNewBuilding("wallCornerUp");
}

void PlayerData::addNewBuilding(const std::string &type) {

}

std::vector<std::string>& PlayerData::GetBuildings()
{
    return Buildings;
}

void PlayerData::Write(ByteStream* stream) const
{
    const int32_t version = 1;
    stream->WriteI32(version);

    stream->WriteI32(money);
    stream->WriteI32(people);
    stream->WriteI32(maxPeople);
    
    stream->WriteFloat(normalMultiplier);
    stream->WriteFloat(winterMultiplier);

    // stream->WriteColor
    stream->WriteU8(color.r);
    stream->WriteU8(color.g);
    stream->WriteU8(color.b);
    stream->WriteU8(color.a);

    // Resources
    stream->WriteI32(resources.size());
    for (auto it : resources)
    {
        stream->WriteString(it.first);
        stream->WriteI32(it.second);
    }

    // Buildings
    {
        stream->WriteI32(Buildings.size());
        const std::string* buildings = Buildings.data();
        for (int32_t index = 0; index < Buildings.size(); index++)
        {
            const std::string* building = buildings + index;
            stream->WriteString(*building);
        }
    }

    // Workers
    stream->WriteI32(humans.size());
    for (auto it : humans)
    {
        const Human* human = it.second;
        stream->WriteString(it.first);
        stream->WriteVector2f(human->getPosition());
        stream->WriteString(human->GetBuildingID());
    }

#if 0
    // Warriors
    stream->WriteI32(warriors.size());
    for (auto it : warriors)
    {
        const Human* human = it.second;
        stream->WriteString(it.first);
        stream->WriteVector2f(human->getPosition());
        stream->WriteString(human->GetBuildingID());
    }
#endif

    // Unlocked Buildings
    stream->WriteI32(buildingsData.size());
    for (auto it : buildingsData)
    {
        stream->WriteString(it.first);
        const ModifiableData* data = &it.second;
        stream->WriteI32(data->efficiency);
        stream->WriteI32(data->level);
    }

}

void PlayerData::Read(ByteStream* stream)
{
    {
        int32_t version = 0;
        version = stream->ReadI32();
        assert(version == 1);
    }

    Clear();

    money = stream->ReadI32();
    people = stream->ReadI32();
    maxPeople = stream->ReadI32();

    normalMultiplier = stream->ReadFloat();
    winterMultiplier = stream->ReadFloat();

    // stream->ReadColor
    color.r = stream->ReadU8();
    color.g = stream->ReadU8();
    color.b = stream->ReadU8();
    color.a = stream->ReadU8();

    // Resources
    {
        int32_t count = stream->ReadI32();
        for(int32_t index = 0; index < count; index++)
        {
            std::string name;
            stream->ReadString(name);
            resources[name] = stream->ReadI32();
        }
    }

    // Buildings
    {
        int32_t count = stream->ReadI32();
        Buildings.resize(count);

        std::string* buildings = Buildings.data();
        for (int32_t index = 0; index < Buildings.size(); index++)
        {
            std::string* building = buildings + index;
            stream->ReadString(*building);
        }
    }


    // Workers
    {
        int32_t count = stream->ReadI32();
        for (int32_t index = 0; index < count; index++)
        {
            std::string ID;
            stream->ReadString(ID);
            sf::Vector2f position; // stream->ReadVector2f()
            position.x = stream->ReadFloat();
            position.y = stream->ReadFloat();
            std::string building_ID;
            stream->ReadString(building_ID);

            MapBuilding* building = dynamic_cast<MapBuilding*>(mapHandle->getObject(building_ID));
            assert(building);

            std::vector<MapTile*> tiles;
            tiles.emplace_back(building->getTilesUnder().front());
            std::string type = "woodcutter";
            
            Human* worker = new Human(
                type,
                ID,
                mapHandle,
                building,
                tiles,
                this,
                40.0f);
            worker->setPosition(position);
            addHuman(ID, worker);

            building->SetWorkerPointer(worker);
        }
    }

#if 0
    // Warriors
    {
        int32_t count = stream->ReadI32();
        for (int32_t index = 0; index < count; index++)
        {
            std::string ID;
            stream->ReadString(ID);
            sf::Vector2f position; // stream->ReadVector2f()
            position.x = stream->ReadFloat();
            position.y = stream->ReadFloat();
            std::string building_ID;
            stream->ReadString(building_ID);

            MapBuilding* building = dynamic_cast<MapBuilding*>(mapHandle->getObject(building_ID));
            assert(building);

            addWarriorID("warrior", building, ID);
            warriors[ID]->setPosition(position);
        }
    }
#endif

    // Unlocked Buildings
    {
        hudHandle->resetBuildingsList();

        int32_t count = stream->ReadI32();
        for (int32_t index = 0; index < count; index++)
        {
            std::string name;
            stream->ReadString(name);

            ModifiableData *data = &buildingsData[name];
            data->efficiency = stream->ReadI32();
            data->level = stream->ReadI32();

            hudHandle->pushBuildMenuItem(name, name);
        }
    }

}

void PlayerData::Clear()
{
    buildingsData.clear();
    Buildings.clear();
    humans.clear();
    warriors.clear();
}

void PlayerData::RecruitUnit(const std::string& type, MapBuilding *building)
{
    if (type == "warrior")
    {
        addWarrior(type, building);
    }

    if (type == "villager")
    {
        addPeople(1);
    }
}

// Sends out a move order to the currently selected units to a specified world location.
// Returns true if the order was processed.
// 
// It's important to note that as of now the target map object is
// pulled out from the global state rather than being found based on the passed cursor position,
// so the function won't behave as expected when called without prior preparation.

bool PlayerData::GiveOrders(sf::Vector2f target_position)
{
    bool result = false;
    //if (!getChosenWarriors().empty())
    //{
        {
            // @NOTE send out an attack order if the player
            // clicked on an enemy building

            auto attack_target = dynamic_cast<MapBuilding*>(getChosenObject()); // @TODO find the target object based on the passed cursor position
            if (attack_target)
            {
                if (attack_target->getOwner() != this) { // @NOTE compare ownership so that we won't let the player to attack its own building
                    giveAttackOrder(attack_target);
                }
            }
        }

        auto start = std::chrono::high_resolution_clock::now();
        giveGoToOrder(mapHandle->getTile(target_position, Map::CheckType::WHOLE));
        auto end = std::chrono::high_resolution_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        float durationMicroseconds = duration.count();
        float durationMilliseconds = durationMicroseconds / 1000.0f;
        float durationSeconds = durationMilliseconds / 1000.0f;

        std::cout << "1): " << durationMilliseconds << " milliseconds" << std::endl;
        std::cout << "2): " << durationSeconds << " seconds" << std::endl;

        //PathfindingMediator* mediator = PathfindingMediator::getInstance();

        result = true;
    //}
    return result;
}

std::map<std::string, Human*>& PlayerData::getChosenWarriors()
{
    return chosenWarriors;
}