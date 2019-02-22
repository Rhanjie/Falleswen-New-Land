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

    virtual void start(){}
    virtual void executeTask();
    virtual void reset();

    std::string getId();
    Status getStatus();

    void setBehaviourIfSuccess(std::function<void()> ifSuccess);
    void setBehaviourIfFail(std::function<void()> ifFail);

    bool finishTask();

protected:
    std::string id;
    Human* executor;
    //sol::state script;

    //[]()->void test;
    std::function<void()> ifSuccess = [&]() {}; //Task*
    std::function<void()> ifFail    = [&]() {};

    Status status = UNFINISHED;
};

#endif //IZOGAME_TASK_H
