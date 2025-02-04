#include "AStar.h"

AStar::~AStar() {

}

void AStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;
    
    this->setStart(newStart);
    this->setTarget(newTarget);
}

void AStar::setStart(MapTile& newStart) {
    start =& newStart;

    if (start != nullptr) {
        start->addNewPathfind(id);
        start->setNodeState(id, Node::Start);
    }
}

void AStar::setTarget(MapTile& newTarget) {
    target =& newTarget;

    if (target != nullptr) {
        target->addNewPathfind(id);
        target->setNodeState(id, Node::Target);
    }
}

void AStar::setRange(unsigned int range) {
    maxCost = range;
}

void AStar::execute() {
    if (start == nullptr || target == nullptr || status != IPathfinding::Working)
        return;

    if (openList.empty() && closedList.empty()) {
        openList.emplace_back(start);
    }

    while (status == IPathfinding::Working) {
        int index = this->findLowestScoreIndex();
        if (index == -1 || openList.empty()){
            status = IPathfinding::NoPath;
            break;
        }

        this->exploreNeighbors(index);

        if (!closedList.empty()) {
            if (countTotalCost(closedList.back()) >= maxCost) {
                status = IPathfinding::NoPath;
                break;
            }

            if (closedList.back() == target) {
                status = IPathfinding::FoundPath;

                return;
            }
        }
    }
}

std::vector<MapTile *>& AStar::getFoundPath() {
    path.clear();

    if (status == IPathfinding::FoundPath) {
        MapTile *tile = closedList.back();

        while (tile->getNode(id)->getParent() != nullptr) {
            path.emplace_back(tile);

            //tile->setColorLua(255, 0, 0);
            tile = tile->getParent(id);
        }

        this->clearAll();
    }

    return path;
}

void AStar::clearAll() {
    this->clearStart();
    this->clearTarget();

    openList.clear();
    closedList.clear();

    status = Status::Working;
}

void AStar::clearStart() {
    start = nullptr;
}

void AStar::clearTarget() {
    target = nullptr;
}

IPathfinding::Status AStar::getStatus() {
    return status;
}

std::string AStar::getId() {
    return id;
}

void AStar::exploreNeighbors(int index) {
    MapTile* tile = *(openList.begin() + index);
    openList.erase(openList.begin() + index);
    closedList.emplace_back(tile);

    tile->addNewPathfind(id);
    tile->setNodeState(id, Node::ClosedList);

    sf::Vector2i position = map->getMapCoordsFromIndex(tile->getIndex());
    std::vector<sf::Vector2i> neighboringPositions {
            sf::Vector2i(position.x + 1, position.y),
            sf::Vector2i(position.x - 1, position.y),
            sf::Vector2i(position.x, position.y + 1),
            sf::Vector2i(position.x, position.y - 1),
    };

    int i = 0;
    int currentCost = 0;
    for (auto& neighboringPosition : neighboringPositions) {
        if (neighboringPosition.x >= 0 && neighboringPosition.x < map->getMapSize().x &&
                neighboringPosition.y >= 0 && neighboringPosition.y < map->getMapSize().y) {

            unsigned int neighborIndex = map->getIndexFromMapCoords(neighboringPosition);
            MapTile *neighbor = map->getTile(neighborIndex);

            currentCost = cost;
            if (i >= 4) {
                currentCost = diagonalCost;

                //TODO: check if obstacle has no side gaps (like walls)
            }

            if (neighbor != nullptr) {
                bool isTheSameObstacle = (
                    neighbor->getObjectOnTile() == start->getObjectOnTile() ||
                    neighbor->getObjectOnTile() == target->getObjectOnTile()
                );

                if (isTheSameObstacle || neighbor->getState() != MapTile::Collision) {
                    float difference = tile->getHeight() - neighbor->getHeight();

                    if (difference > -15 && difference < 15) {
                        if (std::find(closedList.begin(), closedList.end(), neighbor) == closedList.end()) {
                            if (std::find(openList.begin(), openList.end(), neighbor) == openList.end()) {
                                openList.push_back(neighbor);
                                neighbor->addNewPathfind(id);
                                openList.back()->setNodeState(id, Node::OpenList);

                                // NOTE(Arc) IMPORTANT The game sometimes crashes here while trying to access the node
                                // returned by openList.back()->getNode(id). Not sure how much of it is an expected behaviour that
                                // can be dealt with an if check, or if it's caused by a bug in an other part of the codebase.

                                Node* node = openList.back()->getNode(id);
                                assert(node != nullptr);

                                openList.back()->getNode(id)->setMovementCost(currentCost);
                                openList.back()->getNode(id)->setHeuristicCost(this->countHeuristic(openList.back()));
                                openList.back()->getNode(id)->setParent(closedList.back()->getNode(id));
                                openList.back()->setParent(id, closedList.back());
                            }
                        }
                    }
                }
            }
        }
    }
}

int AStar::countTotalCost(MapTile* tile) {
    sf::Vector2i difference = Camera::getMapPosition(target->getCenterPosition()) - Camera::getMapPosition(tile->getCenterPosition());
    difference.x = abs(difference.x) * cost;
    difference.y = abs(difference.y) * cost;

    int heuristic = difference.x + difference.y;

    Node* node = tile->getNode(id);
    if (node == nullptr) {
        Logger::debug("The node is not found");

        this->status = Status::NoPath;

        return heuristic;
    }

    Node* parent = node->getParent();
    if (parent != nullptr)
        node->setMovementCost(parent->getMovementCost() + cost);
    else node->setMovementCost(cost);

    node->setHeuristicCost(heuristic);

    return heuristic + node->getMovementCost();
}

int AStar::findLowestScoreIndex() {
    int lowestF = maxCost;
    int index = -1;

    for (int i = 0; i < openList.size(); i++) {
        int countedTotalCost = this->countTotalCost(openList[i]);

        if (lowestF > countedTotalCost) {
            lowestF = countedTotalCost;

            index = i;
        }
    }

    return index;
}

int AStar::countHeuristic(MapTile *tile) {
    sf::Vector2i difference = Camera::getMapPosition(target->getCenterPosition()) - Camera::getMapPosition(tile->getCenterPosition());
    difference.x = abs(difference.x) * cost;
    difference.y = abs(difference.y) * cost;

    return difference.x + difference.y;
}