#include "Task.h"
#include "Human.h"

Task::Task(const std::string& id, Human* executor) {
    this->executor = executor;

    //script.open_libraries(sol::lib::base);
    //script.script_file("assets/scripts/goToPosition.lua");
    //script["X"] = position.x;
    //script["Y"] = position.y;
}

/**void Task::executeTask() {
    //script["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(script.get<float>("X"), script.get<float>("Y")));
}**/

std::string Task::getId() {
    return id;
}

bool Task::isFinished() {
    return finished;
}

TaskGoTo::TaskGoTo(const std::string& id, Human* executor, sf::Vector2f newPosition)
    : Task(id, executor) {

    this->newPosition = newPosition;
}

void TaskGoTo::executeTask() {
    executor->setAnimation("walk");

    float speed = executor->getSpeed() * DeltaTime::getDt();

    //TODO: Implement A* algorithm
    if (executor->getPosition().x < newPosition.x)
        executor->move(sf::Vector2f(speed, 0));
    else if (executor->getPosition().x > newPosition.x)
        executor->move(sf::Vector2f(-speed, 0));

    if (executor->getPosition().y < newPosition.y)
        executor->move(sf::Vector2f(0, speed));
    else if (executor->getPosition().y > newPosition.y)
        executor->move(sf::Vector2f(0, -speed));

    /*if ((executor->getPosition().x < newPosition.x && executor->getPosition().x + speed > newPosition.x) ||
        (executor->getPosition().x > newPosition.x && executor->getPosition().x - speed < newPosition.x))
        executor->setPosition(sf::Vector2f(newPosition.x, executor->getPosition().y));

    if ((executor->getPosition().y < newPosition.y && executor->getPosition().y + speed > newPosition.y) ||
        (executor->getPosition().y > newPosition.y && executor->getPosition().y - speed < newPosition.y))
        executor->setPosition(sf::Vector2f(executor->getPosition().x, newPosition.y));*/

    if (sf::Vector2i(executor->getPosition()) == sf::Vector2i(newPosition))
        finished = true;
}