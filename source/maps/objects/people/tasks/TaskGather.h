#ifndef FALLESWEN_TASKGATHER_H
#define FALLESWEN_TASKGATHER_H

#include "Task.h"
#include "../../MapObject.h"

class Human;
class TaskGather: public Task {
public:
    TaskGather(const std::string& id, Human* executor, const std::vector<std::string>& targetTypes, float seconds, bool remove, const std::string& animationId = "gather");

    void start() override;
    void executeTask() override;

    MapObject* getTarget();

    static void registerForLua();

    void forceFinish() override;

private:
    //TODO: Fix clock
    double timer = 0;
    double howLong = 0;
    bool remove = false;

    std::vector<std::string> targetTypes;
    MapObject* target = nullptr;
};

#endif //FALLESWEN_TASKGATHER_H
