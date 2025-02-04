#include "DijkstraPathfinding.h"

DijkstraPathfinding::DijkstraPathfinding() {

}

DijkstraPathfinding::~DijkstraPathfinding() {

}

void DijkstraPathfinding::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {

}

void DijkstraPathfinding::setStart(MapTile& newStart) {

}

void DijkstraPathfinding::setTarget(MapTile& newTarget) {

}

void DijkstraPathfinding::setRange(unsigned int range) {

}

void DijkstraPathfinding::execute() {

}

std::vector<MapTile *>& DijkstraPathfinding::getFoundPath() {
    return <#initializer#>;
}

void DijkstraPathfinding::clearAll() {

}

void DijkstraPathfinding::clearStart() {

}

void DijkstraPathfinding::clearTarget() {

}

IPathfinding::Status DijkstraPathfinding::getStatus() {
    return IPathfinding::FoundPath;
}

std::string DijkstraPathfinding::getId() {
    return std::string();
}

std::string DijkstraPathfinding::getAlgorithmName() const {
    return std::string();
}