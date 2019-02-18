#include "TaskGoTo.h"
#include "Human.h"
#include "../../../utilities/Camera.h"

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition)
        : Task(id, executor) {

    this->newPosition = newPosition;
}

TaskGoTo::TaskGoTo(const std::string &id, Human *executor, const std::string &targetId)
        : Task(id, executor) {

    this->newPosition = this->findClosestObject(targetId);
}

void TaskGoTo::start() {
    if (pathfinder == nullptr)
        this->findNewPath(executor->getPosition(), newPosition);

    if (sf::Vector2i(executor->getPosition()) == sf::Vector2i(newPosition)) {
        status = FINISHED;

        return;
    }
}

void TaskGoTo::executeTask() {
    if (pathfinder->getStatus() == Pathfinder::FoundPath || found) {
        if (!found) {
            found = true;

            path = pathfinder->getFoundPath();
            if (!path.empty()) {
                currentTile = path.back();
                executor->setAnimation("walk");

                if (currentTile == nullptr) {
                    status = BROKEN; return;
                }

            }

            else { status = BROKEN; return; }
        }

        executorSpeed = executor->getSpeed() * DeltaTime::getDt();
        sf::Vector2f moveOffset = sf::Vector2f(0, 0);

        if (executor->getPosition().x < currentTile->getCenterPosition().x)
            moveOffset.x = executorSpeed;
        else if (executor->getPosition().x > currentTile->getCenterPosition().x)
            moveOffset.x = -executorSpeed;

        if (executor->getPosition().y < currentTile->getCenterPosition().y)
            moveOffset.y = executorSpeed / 2;
        else if (executor->getPosition().y > currentTile->getCenterPosition().y)
            moveOffset.y = -executorSpeed / 2;

        if (moveOffset != sf::Vector2f(0, 0))
            executor->move(moveOffset);

        if ((executor->getPosition().x < currentTile->getCenterPosition().x && executor->getPosition().x + executorSpeed > currentTile->getCenterPosition().x) ||
            (executor->getPosition().x > currentTile->getCenterPosition().x && executor->getPosition().x - executorSpeed < currentTile->getCenterPosition().x))
            executor->setPosition(sf::Vector2f(currentTile->getCenterPosition().x, executor->getPosition().y));

        if ((executor->getPosition().y < currentTile->getCenterPosition().y && executor->getPosition().y + executorSpeed > currentTile->getCenterPosition().y) ||
            (executor->getPosition().y > currentTile->getCenterPosition().y && executor->getPosition().y - executorSpeed < currentTile->getCenterPosition().y))
            executor->setPosition(sf::Vector2f(executor->getPosition().x, currentTile->getCenterPosition().y));

        //TODO: Slightly randomize workers' path
        if (executor->getPosition() == currentTile->getCenterPosition()) {
        //if (Camera::getMapPosition(executor->getPosition()) == Camera::getMapPosition(currentTile->getCenterPosition())) {
            //if (rand() % 100 < (int)probability) {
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

                if (currentTile->getObjectOnTile() != nullptr && currentTile->getObjectOnTile()->getMovingBlock())
                    this->findNewPath(executor->getPosition(), newPosition);
            //}

            //else probability += 50 * DeltaTime::getDt();
        }
    }

    else if (pathfinder->getStatus() == Pathfinder::NoPath)
        status = BROKEN;

    else pathfinder->update();
}

void TaskGoTo::findNewPath(sf::Vector2f start, sf::Vector2f target) {
    delete pathfinder;
    unsigned int index = 0;

    Map *map = executor->getOwner()->getMapHandle();
    std::string uniqueId = executor->getName() + std::to_string(start.x) + std::to_string(start.y) +
                           std::to_string(rand()%1000) + std::to_string(target.x) + std::to_string(target.y);

    pathfinder = new Pathfinder(uniqueId, *map);

    index = map->getTileIndex(start);
    pathfinder->setStart(*map->getTile(index));

    index = map->getTileIndex(target);
    pathfinder->setTarget(*map->getTile(index));
    pathfinder->setRange(10000);

    executor->setAnimation("idle");
    found = false;
}

//TODO: Improve that ugly method
sf::Vector2f TaskGoTo::findClosestObject(const std::string &id) {
    sf::Vector2i tiledPosition = Camera::getMapPosition(executor->getPosition());

    for (int y = tiledPosition.y; y < tiledPosition.y + 5; y++) {
        for (int x = tiledPosition.x - 2; x < tiledPosition.x + 2; x++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapObject *object = tile->getObjectOnTile();

                if (object != nullptr && object->getType() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int y = tiledPosition.y; y > tiledPosition.y - 5; y--) {
        for (int x = tiledPosition.x - 2; x < tiledPosition.x + 2; x++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapObject *object = tile->getObjectOnTile();

                if (object != nullptr && object->getType() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int x = tiledPosition.x; x < tiledPosition.x + 5; x++) {
        for (int y = tiledPosition.y - 2; y < tiledPosition.y + 2; y++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapObject *object = tile->getObjectOnTile();

                if (object != nullptr && object->getType() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int x = tiledPosition.x; x > tiledPosition.x - 5; x--) {
        for (int y = tiledPosition.y - 2; y < tiledPosition.y + 2; y++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapObject *object = tile->getObjectOnTile();

                if (object != nullptr && object->getType() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    return executor->getPosition();
}