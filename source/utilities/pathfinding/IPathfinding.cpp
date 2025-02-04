#include "IPathfinding.h"

void IPathfinding::setStart(MapTile& newStart) {
    start = &newStart;

    if (start != nullptr) {
        start->addNewPathfind(id);
        start->setNodeState(id, Node::Start);
    }
}

void IPathfinding::setTarget(MapTile& newTarget) {
    target = &newTarget;

    if (target != nullptr) {
        target->addNewPathfind(id);
        target->setNodeState(id, Node::Target);
    }
}

void IPathfinding::setRange(unsigned int range) {
    maxCost = range;
}

void IPathfinding::clearAll() {
    this->clearStart();
    this->clearTarget();

    openList.clear();
    closedList.clear();

    status = Status::Working;
}

void IPathfinding::clearStart() {
    start = nullptr;
}

void IPathfinding::clearTarget() {
    target = nullptr;
}

std::string AStar::getId() {
    return id;
}

IPathfinding::Status AStar::getStatus() {
    return status;
}