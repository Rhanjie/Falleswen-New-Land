#include "TaskGather.h"
#include "Human.h"
#include "../../players/PlayerData.h"
#include "../../maps/Map.h"

TaskGather::TaskGather(const std::string& id, Human* executor, const std::string& targetId)
        : Task(id, executor) {

    this->targetId = targetId;
}

void TaskGather::start() {
    //target = executor->getOwner()->getMapHandle()->getTile(executor->getPosition())->getObjectIdOnTile();
    target = executor->getOwner()->getMapHandle()->getObject(executor->getPosition());

    if (target == nullptr || target->getId() != targetId)
        finished = true;

    executor->setAnimation("gather");
}

void TaskGather::executeTask() {
    timer += 1 * DeltaTime::getDt();

    //if (clock.getElapsedTime() >= sf::seconds(5))
    if (timer >= 3) {
        //target = executor->getOwner()->getMapHandle()->getTile(executor->getPosition())->getObjectOnTile();
        target = executor->getOwner()->getMapHandle()->getObject(executor->getPosition());

        if (target != nullptr) {
            //auto it = executor->getOwner()->getMapHandle()->getObjectIterator(target);
            std::string objectId = executor->getOwner()->getMapHandle()->getObjectId(executor->getPosition());
            executor->getOwner()->getMapHandle()->setObject("smallBush", *executor->getOwner());
            //executor->getOwner()->getMapHandle()->removeObject(objectId);
        }

        //TODO: Add items to the worker's inventory
        finished = true;
    }
}