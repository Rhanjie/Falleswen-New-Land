#ifndef IZOGAME_TASK_H
#define IZOGAME_TASK_H

#include <SFML/Graphics.hpp>
#include "../../../utilities/graphics/Animation.h"
#include "../../../utilities/DeltaTime.h"
#include <cmath>

///Todo: Add Lua support for workers' tasks

class Human;
class Task {
public:
    Task(const std::string& id, Human* executor);

    enum Status {UNFINISHED, BROKEN, FINISHED};

    virtual void start() = 0;
    virtual void executeTask() = 0;

    std::string getId();
    Status getStatus();

protected:
    std::string id;
    //sol::state script;
    Human* executor;

    Status status = UNFINISHED;

};

#endif //IZOGAME_TASK_H
