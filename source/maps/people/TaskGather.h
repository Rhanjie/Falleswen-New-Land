#ifndef IZOGAME_TASKGATHER_H
#define IZOGAME_TASKGATHER_H

#include "Task.h"
#include "../../maps/objects/MapPlant.h"

class Human;
class TaskGather: public Task {
public:
    TaskGather(const std::string& id, Human* executor, MapPlant* target = nullptr);

    void executeTask() override;

private:
    //TODO: Fix clock
    sf::Clock clock;
    double timer = 0;

    MapPlant* target;

};

#endif //IZOGAME_TASKGATHER_H
