#include "IPathfinding.h"
#include "../../maps/tiles/MapTile.h"

MapTile* IPathfinding::getStart() {
    return start;
}

MapTile* IPathfinding::getTarget() {
    return target;
}

void IPathfinding::setStart(MapTile& newStart) {
    start = &newStart;

    if (start != nullptr) {
        start->getNode(id)->setState(Node::Start);
    }
}

void IPathfinding::setTarget(MapTile& newTarget) {
    target = &newTarget;

    if (target != nullptr) {
        target->getNode(id)->setState(Node::Target);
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

std::string IPathfinding::getId() {
    return id;
}

IPathfinding::Status IPathfinding::getStatus() {
    return status;
}