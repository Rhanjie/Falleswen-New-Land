#ifndef IZOGAME_TASKGATHER_H
#define IZOGAME_TASKGATHER_H

#include "Task.h"
#include "../../maps/objects/MapPlant.h"

class Human;
class TaskGather: public Task {
public:
    TaskGather(const std::string& id, Human* executor, const std::string& targetType);

    void start() override;
    void executeTask() override;

private:
    //TODO: Fix clock
    sf::Clock clock;
    double timer = 0;

    std::string targetType = "";
    MapPlant* target = nullptr;

};

#endif //IZOGAME_TASKGATHER_H
