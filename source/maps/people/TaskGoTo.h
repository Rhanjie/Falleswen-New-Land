#ifndef IZOGAME_TASKGOTO_H
#define IZOGAME_TASKGOTO_H

#include "Task.h"
//#include "../../utilities/Camera.h"

class Human;
class TaskGoTo: public Task {
public:
    TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition);
    TaskGoTo(const std::string& id, Human* executor, const std::string& targetId);

    void start() override;
    void executeTask() override;

private:
    sf::Vector2f newPosition;
    float executorSpeed;

    sf::Vector2f findClosestObject(const std::string& id);

};

#endif //IZOGAME_TASKGOTO_H
