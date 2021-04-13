#include "TaskGoTo.h"
#include "../Human.h"
#include "../../../../utilities/Camera.h"

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, int index, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->setIndex(index);
    operatingRange = executor->getRange();
}

TaskGoTo::TaskGoTo(const std::string &id, Human *executor, const std::string& targetId, unsigned int range, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->setTargetId(targetId);
    this->setRange(executor->getRange());
    operatingRange = executor->getRange();
}

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, MapObject* target, const std::string& animationId)
    : Task(id, executor, animationId) {

    this->setTarget(target);
    operatingRange = executor->getRange();
}

void TaskGoTo::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<TaskGoTo>(
            "TaskGoTo", sol::constructors<
                    TaskGoTo(const std::string&, Human*, int, const std::string&),
                    TaskGoTo(const std::string&, Human*, const std::string&, unsigned int, const std::string&),
                    TaskGoTo(const std::string&, Human*, MapObject*, const std::string&)>(),
            sol::base_classes, sol::bases<Task>()
            //TODO: Register all properties and methods
    );
}

void TaskGoTo::start() {
    Task::start();

    if (!targetId.empty()) {
        this->index = this->findClosestObject(targetId, range);
    }

    else if (index == 0) {
        status = BROKEN;

        return;
    }

    if (pathfinder == nullptr) {
        this->findNewPath(executor->getTilesUnder().back()->getIndex(), index);

        std::thread findPathThread(&Pathfinder::execute, pathfinder);
        findPathThread.detach();

        executor->setAnimation("idle");
    }

    if (executor->getTileIndex() == index) {
        status = FINISHED;

        return;
    }
}

void TaskGoTo::executeTask() {
    Task::executeTask();

    if (pathfinder == nullptr || status != UNFINISHED) {
        return;
    }

    if (pathfinder->getStatus() == Pathfinder::FoundPath || found) {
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

        //TODO: Check if distance is lower than max range

        Map* map = executor->getMapHandle();
        sf::Vector2f targetPosition = (targetObject != nullptr)
            ? targetObject->getPosition()
            : map->getTile(index)->getSurfaceCenter();
        
        sf::Vector2 difference = executor->getPosition() - targetPosition;
        float distance = sqrt(pow(difference.x, 2.0f) + pow(difference.y, 2.0f));
        
        if (distance <= operatingRange) {
            status = FINISHED;
            path.clear();
            
            return;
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

            MapObject* objectOnTile = currentTile->getObjectOnTile();
            if (objectOnTile != nullptr && objectOnTile != previousObject
             && objectOnTile != targetObject && objectOnTile->getMovingBlock()) {
                this->findNewPath(executor->getTileIndex(), index);

                std::thread findPathThread(&Pathfinder::execute, pathfinder);
                findPathThread.detach();
            }
        }
    }

    else if (pathfinder->getStatus() == Pathfinder::NoPath)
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

void TaskGoTo::findNewPath(int start, int target) {
    MapTile* tile = nullptr;

    Map *map = executor->getMapHandle();
    std::string uniqueId = executor->getName() + std::to_string(start) +
                           std::to_string(randInt(1000)) + std::to_string(target);

    pathfinder = new Pathfinder(uniqueId, *map);

    tile = map->getTile(start);
    pathfinder->setStart(*tile);
    previousObject = tile->getObjectOnTile();

    tile = map->getTile(target);
    pathfinder->setTarget(*tile);
    pathfinder->setRange(10000);

    if (targetObject == nullptr)
        targetObject = tile->getObjectOnTile();

    executor->setAnimation("idle");
    found = false;

    currentDirection = AUTOMATIC;
}

unsigned int TaskGoTo::findClosestObject(const std::string &id, int steps) {
    sf::Vector2i tiledPosition = executor->getTiledPosition();

    for (int step = 1; step < steps + 1; step++) {
        for (int y = tiledPosition.y - step; y < tiledPosition.y - step + (1 + step * 2); y++){
            MapTile *tile = this->checkObject(sf::Vector2i(tiledPosition.x - step, y), id);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int y = tiledPosition.y - step; y < tiledPosition.y - step + (1 + step * 2); y++){
            MapTile *tile = this->checkObject(sf::Vector2i(tiledPosition.x + step, y), id);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int x = tiledPosition.x - step; x < tiledPosition.x - step + (1 + step * 2); x++){
            MapTile *tile = this->checkObject(sf::Vector2i(x, tiledPosition.y - step), id);

            if (tile != nullptr)
                return tile->getIndex();
        }

        for (int x = tiledPosition.x - step; x < tiledPosition.x - step + (1 + step * 2); x++){
            MapTile *tile = this->checkObject(sf::Vector2i(x, tiledPosition.y + step), id);

            if (tile != nullptr)
                return tile->getIndex();
        }
    }

    status = BROKEN;
    return executor->getTilesUnder().back()->getIndex();
}

MapTile *TaskGoTo::checkObject(sf::Vector2i tiledPosition, const std::string &id) {
    auto map = executor->getMapHandle();

    unsigned int checkedIndex = map->getIndexFromMapCoords(tiledPosition);
    MapTile* tile = tile = map->getTile(checkedIndex);

    if (tile != nullptr) {
        MapObject *object = tile->getObjectOnTile();

        if (object != nullptr && object->getType() == id && object->isMaxLevel())
            return tile;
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

void TaskGoTo::setIndex(int index) {
    this->targetId = "";
    this->index = index;
}

void TaskGoTo::setTarget(MapObject* target) {
    int index = (target != nullptr) ? target->getLowestTile()->getIndex() : 0;

    targetObject = target;

    this->setIndex(index);
    this->setTargetId(targetId);
}

void TaskGoTo::setPosition(sf::Vector2f position) {
    this->position = position;

    if (targetId.empty() || index == 0) {
        auto mapHandle = executor->getMapHandle();

        auto tile = mapHandle->getTile(position, Map::CheckType::SURFACE);
        if (tile == nullptr) {
            this->position = sf::Vector2f();

            return;
        }

        index = tile->getIndex();
    }
}

void TaskGoTo::setTargetId(const std::string &targetId) {
    this->targetId = targetId;
}

void TaskGoTo::setRange(unsigned int range) {
    this->range = range;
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
