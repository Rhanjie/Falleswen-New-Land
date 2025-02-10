#include "AStar.h"
#include "../../../maps/Map.h"
#include "../../../maps/tiles/MapTile.h"

AStar::~AStar() {

}

void AStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;
    
    this->setStart(newStart);
    this->setTarget(newTarget);
}

void AStar::execute() {
    if (start == nullptr || target == nullptr || status != IPathfinding::Working) {
        status = Status::NoPath;
        return;
    }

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

std::vector<MapTile*>& AStar::getFoundPath() {
    path.clear();

    if (status == IPathfinding::FoundPath) {
        MapTile *tile = closedList.back();

        while (tile->getNode(id)->getParent() != nullptr) {
            path.emplace_back(tile);

            tile->setColor(sf::Color(0, 255, 0));
            tile = tile->getNode(id)->getParent()->getTile();
        }

        this->clearAll();
    }

    return path;
}

std::string AStar::getAlgorithmName() const {
    return "A*";
}

void AStar::exploreNeighbors(int index) {
    MapTile* tile = *(openList.begin() + index);
    openList.erase(openList.begin() + index);
    closedList.emplace_back(tile);

    tile->getNode(id)->setState(Node::ClosedList);

    int i = 0;
    int currentCost = 0;
    for (MapTile* neighbor : map->getNeighbors(tile)) {
        currentCost = cost;

        if (neighbor == nullptr)
            continue;

        bool isTheSameObstacle = neighbor->getObjectOnTile() != nullptr && (
            neighbor->getObjectOnTile() == start->getObjectOnTile() ||
            neighbor->getObjectOnTile() == target->getObjectOnTile()
        );

        if (isTheSameObstacle || neighbor->getState() != MapTile::Collision) {
            float difference = tile->getHeight() - neighbor->getHeight();

            //if (difference > -15 && difference < 15) {
                if (std::find(closedList.begin(), closedList.end(), neighbor) == closedList.end()) {
                    if (std::find(openList.begin(), openList.end(), neighbor) == openList.end()) {
                        openList.push_back(neighbor);

                        Node* neighborNode = neighbor->getNode(id);
                        neighborNode->setState(Node::OpenList);
                        neighborNode->setMovementCost(currentCost);
                        neighborNode->setHeuristicCost(this->countHeuristic(openList.back()));
                        neighborNode->setParent(closedList.back()->getNode(id));
                    }
                }
            //}
        }
    }
}

int AStar::countTotalCost(MapTile* tile) {
    sf::Vector2i targetMapPosition = Camera::getMapPosition(target->getCenterPosition());
    sf::Vector2i tileMapPosition = Camera::getMapPosition(tile->getCenterPosition());
    sf::Vector2i difference = targetMapPosition - tileMapPosition;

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
    sf::Vector2i startCoords = map->getMapCoordsFromIndex(tile->getIndex());;
    sf::Vector2i targetCoords = map->getMapCoordsFromIndex(target->getIndex());;
    sf::Vector2i difference = targetCoords - startCoords;

    difference.x = abs(difference.x) * cost;
    difference.y = abs(difference.y) * cost;

    return difference.x + difference.y;
}