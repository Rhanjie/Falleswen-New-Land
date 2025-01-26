#ifndef FALLESWEN_TASKWAIT_H
#define FALLESWEN_TASKWAIT_H

#include "Task.h"
//#include "../../utilities/Camera.h"
#include "../../../../utilities/pathfinding/PathfinderLegacy.h"

class Human;
class TaskWait: public Task {
public:
    TaskWait(const std::string& id, Human* executor, float seconds, const std::string& animationId = "idle");

    void start() override;
    void executeTask() override;

    void forceFinish() override;

private:
    float timer = 0;

    float timeToEnd = 0;
};

#endif //FALLESWEN_TASKWAIT_H
