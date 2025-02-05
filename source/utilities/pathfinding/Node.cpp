#include "Node.h"
#include "../../maps/tiles/MapTile.h"

Node::Node(MapTile* tileHandler) {
    this->tileHandler = tileHandler;
}

MapTile* Node::getTile() const {
    return tileHandler;
}

void Node::setParent(Node* newParent) {
    parent = newParent;
}

Node* Node::getParent() const {
    return parent;
}

void Node::setState(Node::State newState) {
    state = newState;
}

Node::State &Node::getState() {
    return state;
}

void Node::setMovementCost(int newCost) {
    movementCost = newCost;
}

int Node::getMovementCost() const {
    return movementCost;
}

void Node::setHeuristicCost(int newCost) {
    heuristicCost = newCost;
}

int Node::getHeuristicCost() const {
    return heuristicCost;
}

//sf::Vector2f Node::getPosition() const {
//    return position;
//}

void Node::resetCosts() {
    movementCost = 0;
}

void Node::resetState() {
    this->setState(State::Unknown);
}

void Node::resetParent() {
    parent = nullptr;
}