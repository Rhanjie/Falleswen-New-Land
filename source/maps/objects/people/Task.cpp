#include "Task.h"
#include "Human.h"

Task::Task(const std::string& id, Human* executor, const std::string& animationId) {
    this->id = id;
    this->executor = executor;
    this->animationId = animationId;

    //script.open_libraries(sol::lib::base);
    //script.script_file("assets/scripts/goToPosition.lua");
    //script["X"] = position.x;
    //script["Y"] = position.y;
}

/*void Task::executeTask() {
    //script["goToPosition"].call<float>(this->getPosition().x, this->getPosition().y, 10.0, DeltaTime::getDt());
    //this->setPosition(sf::Vector2f(script.get<float>("X"), script.get<float>("Y")));
}*/

void Task::start() {
    this->reset();
}

void Task::executeTask() {
    if (finishTask())
        return;

    executor->setAnimation(animationId);
}

void Task::reset() {
    status = UNFINISHED;
    executedFinishCode = false;
}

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

bool Task::finishTask() {
    if (!executedFinishCode && status != UNFINISHED) {
        executedFinishCode = true;

        switch (status) {
            case FINISHED:
                this->ifSuccess();
                return true;

            case BROKEN:
                this->ifFail();
                executor->setAnimation("idle");
                return true;

            default:
                return false;
        }
    }

    else return false;
}