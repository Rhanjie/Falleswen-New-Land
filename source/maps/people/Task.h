#ifndef IZOGAME_TASK_H
#define IZOGAME_TASK_H

#include <SFML/Graphics.hpp>
#include "../../utilities/graphics/Animation.h"
#include "../../utilities/DeltaTime.h"
#include <cmath>

///Todo: Add Lua support for workers' tasks

class Human;
class Task {
public:
    Task(const std::string& id, Human* executor);

    virtual void executeTask() = 0;

    std::string getId();
    bool isFinished();

protected:
    std::string id;
    //sol::state script;
    Human* executor;

    bool finished = false;

};

class TaskGoTo: public Task {
public:
    TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition);

    void executeTask() override;

private:

    sf::Vector2f newPosition;


};

#endif //IZOGAME_TASK_H
