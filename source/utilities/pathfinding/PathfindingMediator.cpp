#include "PathfindingMediator.h"

PathfindingMediator* PathfindingMediator::instance = nullptr;

PathfindingMediator* PathfindingMediator::getInstance() {
    if (instance == nullptr)
        instance = new PathfindingMediator();

    return instance;
}