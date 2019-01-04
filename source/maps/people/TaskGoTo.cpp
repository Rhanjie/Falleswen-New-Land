#include "TaskGoTo.h"
#include "Human.h"
#include "../../utilities/Camera.h"

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition)
        : Task(id, executor) {

    this->newPosition = newPosition;
}

TaskGoTo::TaskGoTo(const std::string &id, Human *executor, const std::string &targetId)
        : Task(id, executor) {

    //TODO: Find closest target
    this->newPosition = this->findClosestObject(targetId);
}

void TaskGoTo::executeTask() {
    float speed = executor->getSpeed() * DeltaTime::getDt();

    //TODO: Implement A* algorithm
    if (executor->getPosition().x < newPosition.x)
        executor->move(sf::Vector2f(speed, 0));
    else if (executor->getPosition().x > newPosition.x)
        executor->move(sf::Vector2f(-speed, 0));

    if (executor->getPosition().y < newPosition.y)
        executor->move(sf::Vector2f(0, speed));
    else if (executor->getPosition().y > newPosition.y)
        executor->move(sf::Vector2f(0, -speed));

    /*if ((executor->getPosition().x < newPosition.x && executor->getPosition().x + speed > newPosition.x) ||
        (executor->getPosition().x > newPosition.x && executor->getPosition().x - speed < newPosition.x))
        executor->setPosition(sf::Vector2f(newPosition.x, executor->getPosition().y));

    if ((executor->getPosition().y < newPosition.y && executor->getPosition().y + speed > newPosition.y) ||
        (executor->getPosition().y > newPosition.y && executor->getPosition().y - speed < newPosition.y))
        executor->setPosition(sf::Vector2f(executor->getPosition().x, newPosition.y));*/

    if (sf::Vector2i(executor->getPosition()) == sf::Vector2i(newPosition))
        finished = true;

    else executor->setAnimation("walk");
}

//TODO: Implement A* algorithm or something
sf::Vector2f TaskGoTo::findClosestObject(const std::string &id) {
    sf::Vector2i tiledPosition = Camera::getMapPosition(executor->getPosition());

    for (int y = tiledPosition.y; y < tiledPosition.y + 5; y++) {
        for (int x = tiledPosition.x - 2; x < tiledPosition.x + 2; x++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapPlant *object = tile->getObjectOnTile();

                if (object != nullptr && object->getId() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int y = tiledPosition.y; y > tiledPosition.y - 5; y--) {
        for (int x = tiledPosition.x - 2; x < tiledPosition.x + 2; x++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapPlant *object = tile->getObjectOnTile();

                if (object != nullptr && object->getId() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int x = tiledPosition.x; x < tiledPosition.x + 5; x++) {
        for (int y = tiledPosition.y - 2; y < tiledPosition.y + 2; y++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapPlant *object = tile->getObjectOnTile();

                if (object != nullptr && object->getId() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    for (int x = tiledPosition.x; x > tiledPosition.x - 5; x--) {
        for (int y = tiledPosition.y - 2; y < tiledPosition.y + 2; y++) {
            sf::Vector2f position = Camera::getIsoPosition(sf::Vector2i(x, y));
            MapTile* tile = executor->getOwner()->getMapHandle()->getTile(position);

            if (tile != nullptr) {
                MapPlant *object = tile->getObjectOnTile();

                if (object != nullptr && object->getId() == id)
                    return tile->getCenterPosition();
            }
        }
    }

    return executor->getPosition();
}
