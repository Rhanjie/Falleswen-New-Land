#include "TaskGoTo.h"
#include "../Human.h"
#include "../../../../utilities/Camera.h"

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, int index, bool ignoreOperatingRange, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->setIndex(index, ignoreOperatingRange);
    operatingRange = executor->getRange();
}

TaskGoTo::TaskGoTo(const std::string &id, Human *executor, std::vector<std::string>& targetIds, unsigned int range, bool ignoreOperatingRange, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->setTargetIds(targetIds, ignoreOperatingRange);
    this->setRange(range);
    operatingRange = executor->getRange();
}

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, MapObject* target, bool ignoreOperatingRange, const std::string& animationId)
    : Task(id, executor, animationId) {

    this->setTarget(target, ignoreOperatingRange);
    operatingRange = executor->getRange();
}

void TaskGoTo::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<TaskGoTo>(
            "TaskGoTo", sol::constructors<
                    TaskGoTo(const std::string&, Human*, int, bool, const std::string&),
                    TaskGoTo(const std::string&, Human*, std::vector<std::string>&, unsigned int, bool, const std::string&),
                    TaskGoTo(const std::string&, Human*, MapObject*, bool, const std::string&)>(),
            sol::base_classes, sol::bases<Task>()
            //TODO: Register all properties and methods
    );
}

void TaskGoTo::start() {
    Task::start();

    if (!targetIds.empty()) {
        this->index = this->findClosestObject(targetIds, range);
    }

    else if (index == 0) {
        status = BROKEN;

        return;
    }

    if (pathfinder == nullptr) {
        this->findNewPath(executor->getTilesUnder().back()->getIndex(), index);

        std::thread findPathThread(&PathfinderLegacy::execute, pathfinder);
        findPathThread.detach();

        executor->setAnimation("idle");
    }

    if (executor->getTileIndex() == index) {
        status = FINISHED;

        return;
    }
}

void TaskGoTo::setIndex(int index, bool ignoreOperatingRange) {
    this->targetIds.clear();
    this->index = index;
    this->ignoreOperatingRange = ignoreOperatingRange;

    //targetObject = nullptr;
    TargetObjectStr.clear();
}

void TaskGoTo::setTarget(MapObject* target, bool ignoreOperatingRange) {
    if (target == nullptr) {
        return;
    }

    auto index = target->getLowestTile()->getIndex();
    auto cachedTargetId = target->getUniqueId();
    //this->setTargetId(cachedTargetId, ignoreOperatingRange);
    this->setIndex(index, ignoreOperatingRange);

    //targetObject = target;
    TargetObjectStr = cachedTargetId;
}

void TaskGoTo::setPosition(sf::Vector2f position, bool ignoreOperatingRange) {
    this->position = position;
    this->ignoreOperatingRange = ignoreOperatingRange;
    //targetObject = nullptr;
    TargetObjectStr.clear();

    if (targetIds.empty() || index == 0) {
        auto mapHandle = executor->getMapHandle();

        auto tile = mapHandle->getTile(position, Map::CheckType::SURFACE);
        if (tile == nullptr) {
            this->position = sf::Vector2f();

            return;
        }

        index = tile->getIndex();
    }
}

void TaskGoTo::setTargetIds(const std::vector<std::string>& targetIds, bool ignoreOperatingRange) {
    this->targetIds = targetIds;
    this->ignoreOperatingRange = ignoreOperatingRange;
}

void TaskGoTo::setRange(unsigned int range) {
    this->range = range;
}

void TaskGoTo::executeTask() {
    Task::executeTask();

    if (pathfinder == nullptr || status != UNFINISHED) {
        return;
    }

    if (pathfinder->getStatus() == PathfinderLegacy::FoundPath || found) {
        if (!found) {
            found = true;

            executor->setAnimation(animationId);
            path = pathfinder->getFoundPath();

            if (!path.empty()) {
                currentTile = path.back();

                if (currentTile == nullptr) {
                    status = BROKEN;

                    return;
                }
            }

            else { status = BROKEN; return; }
        }

        executorSpeed = executor->getSpeed() * DeltaTime::getDt();
        sf::Vector2f tilePoint = (path.size() == 1 && position != sf::Vector2f())
                ? position : currentTile->getCenterPosition();

        this->moveToPosition(tilePoint);

        if (!ignoreOperatingRange) {
            Map* map = executor->getMapHandle();

            sf::Vector2 difference = executor->getPosition() - targetPosition;
            float distance = sqrt(pow(difference.x, 2.0f) + pow(difference.y, 2.0f));

            //TODO: For debug purposes
            if (executor->getType() == "warrior") {
                std::cout << "Difference: " << difference.x << " , " << difference.y << std::endl;
                std::cout << "Distance: " << distance << std::endl;
            }

            if (distance <= operatingRange) {
                status = FINISHED;
                path.clear();

                return;
            }
        }
        

        MapTile* tileUnderFeet = executor->getLowestTile();
        if (tileUnderFeet != currentTile && !path.empty()) {

            //TODO: Smoothly correct worker's Y position
            if (!executor->getMapHandle()->ifTileIsOnThePos(executor->getPosition(), tileUnderFeet, Map::SURFACE)) {
                executor->move(sf::Vector2f(0.f, tileUnderFeet->getHeight() - currentTile->getHeight()));

                executor->setTileUnderFeet(currentTile);
                currentDirection = AUTOMATIC;
            }
        }

        //TODO: Slightly randomize workers' path
        if (executor->getPosition() == tilePoint) {
            path.erase(path.end() - 1);

            probability = 0;

            if (path.empty()) {
                status = FINISHED;

                return;
            }

            currentTile = path.back();
            if (currentTile == nullptr) {
                status = FINISHED;

                return;
            }

            updateDirection();

            MapObject* targetObject = GetTargetObjectPointer();
            if (targetObject)
            {
                MapObject* objectOnTile = currentTile->getObjectOnTile();
                if (objectOnTile != nullptr && objectOnTile != previousObject
                    && objectOnTile != targetObject && objectOnTile->getMovingBlock()) {
                    this->findNewPath(executor->getTileIndex(), index);

                    std::thread findPathThread(&PathfinderLegacy::execute, pathfinder);
                    findPathThread.detach();
                }
            }
        }
    }

    else if (pathfinder->getStatus() == PathfinderLegacy::NoPath)
        status = BROKEN;

    //else pathfinder->update();
}

void TaskGoTo::moveToPosition(sf::Vector2f newPosition) {
    sf::Vector2f moveOffset = sf::Vector2f(0, 0);

    if (currentDirection == AUTOMATIC) {
        if (executor->getPosition().x < newPosition.x) {
            moveOffset.x = executorSpeed;
        }

        else if (executor->getPosition().x > newPosition.x) {
            moveOffset.x = -executorSpeed;
        }

        if (executor->getPosition().y < newPosition.y) {
            moveOffset.y = executorSpeed / 2;
        }

        else if (executor->getPosition().y > newPosition.y) {
            moveOffset.y = -executorSpeed / 2;
        }
    }

    else {
        if (currentDirection == UP) {
            moveOffset.x = executorSpeed;
            moveOffset.y = -executorSpeed / 2;
        }

        else if (currentDirection == DOWN) {
            moveOffset.x = -executorSpeed;
            moveOffset.y = executorSpeed / 2;
        }

        else if (currentDirection == LEFT) {
            moveOffset.x = -executorSpeed;
            moveOffset.y = -executorSpeed / 2;
        }

        else if (currentDirection == RIGHT) {
            moveOffset.x = executorSpeed;
            moveOffset.y = executorSpeed / 2;
        }
    }

    if (moveOffset != sf::Vector2f(0, 0)) {
        executor->move(moveOffset);
    }

    if (currentDirection == AUTOMATIC) {
        this->eliminateSpeedInccuracy(newPosition);
    }
}

void TaskGoTo::eliminateSpeedInccuracy(sf::Vector2f newPosition) {
    sf::Vector2f fixedPosition = executor->getPosition();

    if ((executor->getPosition().x < newPosition.x && executor->getPosition().x + executorSpeed > newPosition.x) ||
        (executor->getPosition().x > newPosition.x && executor->getPosition().x - executorSpeed < newPosition.x)) {
        fixedPosition.x = newPosition.x;
    }

    if ((executor->getPosition().y < newPosition.y && executor->getPosition().y + executorSpeed > newPosition.y) ||
        (executor->getPosition().y > newPosition.y && executor->getPosition().y - executorSpeed < newPosition.y)) {
        fixedPosition.y = newPosition.y;
    }

    if (executor->getPosition() != fixedPosition) {
        executor->setPosition(fixedPosition);
    }
}

MapObject* TaskGoTo::GetTargetObjectPointer()
{
    MapObject* result = executor->getMapHandle()->getObject(TargetObjectStr);
    return result;
}

void TaskGoTo::findNewPath(int start, int target) {
    MapTile* tile = nullptr;

    Map *map = executor->getMapHandle();
    std::string uniqueId = executor->getName() + std::to_string(start) +
                           std::to_string(randInt(1000)) + std::to_string(target);

    pathfinder = new PathfinderLegacy(uniqueId, *map);

    tile = map->getTile(start);
    pathfinder->setStart(*tile);
    previousObject = tile->getObjectOnTile();

    tile = map->getTile(target);
    pathfinder->setTarget(*tile);
    pathfinder->setRange(10000);

    MapObject* targetObject = GetTargetObjectPointer();
    if (targetObject == nullptr)
        targetObject = tile->getObjectOnTile();

    targetPosition = (targetObject != nullptr)
        ? targetObject->getCenterPosition()
        : map->getTile(index)->getSurfaceCenter();

    executor->setAnimation("idle");
    found = false;

    currentDirection = AUTOMATIC;
}

unsigned int TaskGoTo::findClosestObject(const std::vector<std::string>& ids, int steps) {
    sf::Vector2i tiledPosition = executor->getTiledPosition();

    for (int step = 1; step < steps + 1; step++) {
        for (int y = tiledPosition.y - step; y < tiledPosition.y - step + (1 + step * 2); y++){
            MapTile *tile = this->checkObject(sf::Vector2i(tiledPosition.x - step, y), ids);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int y = tiledPosition.y - step; y < tiledPosition.y - step + (1 + step * 2); y++){
            MapTile *tile = this->checkObject(sf::Vector2i(tiledPosition.x + step, y), ids);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int x = tiledPosition.x - step; x < tiledPosition.x - step + (1 + step * 2); x++){
            MapTile *tile = this->checkObject(sf::Vector2i(x, tiledPosition.y - step), ids);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int x = tiledPosition.x - step; x < tiledPosition.x - step + (1 + step * 2); x++){
            MapTile *tile = this->checkObject(sf::Vector2i(x, tiledPosition.y + step), ids);

            if (tile != nullptr)
                return tile->getIndex();
        }
    }

    status = BROKEN;
    return executor->getTilesUnder().back()->getIndex();
}

MapTile *TaskGoTo::checkObject(sf::Vector2i tiledPosition, const std::vector<std::string>& ids) {
    auto map = executor->getMapHandle();

    unsigned int checkedIndex = map->getIndexFromMapCoords(tiledPosition);
    MapTile* tile = tile = map->getTile(checkedIndex);

    if (tile != nullptr) {
        MapObject *object = tile->getObjectOnTile();

        for (auto id : ids) {
            if (object != nullptr && object->getType() == id && object->isMaxLevel()) {
                return tile;
            }
        }
    }

    return nullptr;
}

void TaskGoTo::reset() {
    path.clear();

    pathfinder = nullptr;
    currentTile = nullptr;

    executorSpeed = 0.0f;
    probability = 0;
    found = false;

    Task::reset();
}

void TaskGoTo::forceFinish() {
    path.clear();

    pathfinder = nullptr;
    currentTile = nullptr;

    executorSpeed = 0.0f;
    probability = 0;
    found = false;

    Task::forceFinish();
}

void TaskGoTo::updateDirection() {
    currentDirection = AUTOMATIC;

    auto mapHandle = executor->getMapHandle();

    sf::Vector2i currMapCoords = mapHandle->getMapCoordsFromIndex(executor->getTileIndex());
    sf::Vector2i nextMapCoords = mapHandle->getMapCoordsFromIndex(currentTile->getIndex());

    if (currMapCoords.x < nextMapCoords.x) {
        currentDirection = RIGHT;
    }

    else if (currMapCoords.x > nextMapCoords.x) {
        currentDirection = LEFT;
    }

    else if (currMapCoords.y > nextMapCoords.y) {
        currentDirection = UP;
    }

    else if (currMapCoords.y < nextMapCoords.y) {
        currentDirection = DOWN;
    }
}
