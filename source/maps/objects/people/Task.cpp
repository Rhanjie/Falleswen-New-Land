#include "Task.h"
#include "Human.h"

Task::Task(const std::string& id, Human* executor) {
    this->executor = executor;

    //script.open_libraries(sol::lib::base);
    //script.script_file("assets/scripts/goToPosition.lua");
    //script["X"] = position.x;
    //script["Y"] = position.y;
}

/*void Task::executeTask() {
    //script["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(script.get<float>("X"), script.get<float>("Y")));
}*/

std::string Task::getId() {
    return id;
}

Task::Status Task::getStatus() {
    return status;
}

void Task::setBehaviourIfSuccess(std::function<void()> ifSuccess) {
    this->ifSuccess = ifSuccess;
}

void Task::setBehaviourIfFail(std::function<void()> ifFail) {
    this->ifFail = ifFail;
}

void Task::reset() {
    status = UNFINISHED;
    this->start();
}

bool Task::finishTask() {
    if (status != UNFINISHED) {
        executor->finishCurrentTask();

        switch (status) {
            case FINISHED:
                ifSuccess();
                return true;

            case BROKEN:
                ifFail();
                return true;

            default:
                return false;
        }
    }

    else return false;
}

void Task::executeTask() {
    if (finishTask())
        return;
}
