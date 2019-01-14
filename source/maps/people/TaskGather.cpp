#include "TaskGather.h"
#include "Human.h"
#include "../../players/PlayerData.h"
#include "../../maps/Map.h"

TaskGather::TaskGather(const std::string& id, Human* executor, const std::string& targetType)
        : Task(id, executor) {

    this->targetType = targetType;
}

void TaskGather::start() {;
    target = executor->getOwner()->getMapHandle()->getObject(executor->getPosition());

    if (target == nullptr || target->getType() != targetType)
        status = BROKEN;

    executor->setAnimation("gather");
}

void TaskGather::executeTask() {
    timer += 1 * DeltaTime::getDt();

    //if (clock.getElapsedTime() >= sf::seconds(5))
    if (timer >= 3) {
        target = executor->getOwner()->getMapHandle()->getObject(executor->getPosition());

        if (target != nullptr) {
            executor->getOwner()->getMapHandle()->removeObject(target->getUniqueId());
        }

        //TODO: Add items to the worker's inventory
        status = FINISHED;
    }
}