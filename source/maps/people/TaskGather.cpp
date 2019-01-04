#include "TaskGather.h"
#include "Human.h"
#include "../../players/PlayerData.h"
#include "../../maps/Map.h"

TaskGather::TaskGather(const std::string& id, Human* executor, const std::string& targetId)
        : Task(id, executor) {

    this->targetId = targetId;
}

void TaskGather::executeTask() {
    executor->setAnimation("gather");
    timer += 1 * DeltaTime::getDt();

    if (target == nullptr) {
        target = executor->getOwner()->getMapHandle()->getTile(executor->getPosition())->getObjectOnTile();

        if (target == nullptr || target->getId() != targetId)
            finished = true;
    }

    //if (clock.getElapsedTime() >= sf::seconds(5))
    if (timer >= 3) {
        auto it = executor->getOwner()->getMapHandle()->getObjectIterator(target);
        executor->getOwner()->getMapHandle()->removeObject(it);

        //TODO: Remove object and add items to the worker's inventory

        finished = true;
    }
}
