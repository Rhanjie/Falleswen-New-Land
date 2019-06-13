#include "TaskGather.h"
#include "Human.h"
#include "../../../players/PlayerData.h"
#include "../../Map.h"

TaskGather::TaskGather(const std::string& id, Human* executor, const std::string& targetType, float seconds, bool remove, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->targetType = targetType;
    this->howLong = seconds;
    this->remove = remove;
}

void TaskGather::start() {
    Task::start();

    unsigned int index = executor->getOwner()->getMapHandle()->getTileIndex(executor->getPosition());
    target = executor->getOwner()->getMapHandle()->getTile(index)->getObjectOnTile();

    if (target == nullptr || target->getType() != targetType)
        status = BROKEN;

    //else executor->setAnimation(animationId);
}

void TaskGather::executeTask() {
    Task::executeTask();

    if (status != UNFINISHED)
        return;

    timer += 1 * DeltaTime::getDt();

    std::cout << timer << " >= " << howLong * multiplier << " ("
    << multiplier << ") " << std::endl;

    if (timer >= howLong * multiplier) {
        unsigned int index = executor->getOwner()->getMapHandle()->getTileIndex(executor->getPosition());
        target = executor->getOwner()->getMapHandle()->getTile(index)->getObjectOnTile();

        if (target != nullptr) {
            if (remove)
                executor->getOwner()->getMapHandle()->removeObject(target->getUniqueId());

            status = FINISHED;
        }

        else status = BROKEN;
    }
}

void TaskGather::reset() {
    timer = 0;
    target = nullptr;

    Task::reset();
}
