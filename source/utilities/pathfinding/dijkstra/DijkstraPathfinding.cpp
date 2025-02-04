#include "DijkstraPathfinding.h"

DijkstraPathfinding::~DijkstraPathfinding() {

}

void DijkstraPathfinding::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {

}

void DijkstraPathfinding::execute() {
    if (!map || !start || !target) {
        status = Status::NoPath;
        return;
    }

    using Pair = std::pair<int, MapTile*>;
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> pq;
    std::unordered_map<MapTile*, int> costMap;
    std::unordered_map<MapTile*, MapTile*> cameFrom;

    pq.emplace(0, start);
    costMap[start] = 0;

    while (!pq.empty()) {
        auto [currentCost, currentTile] = pq.top();
        pq.pop();

        if (currentTile == target) {
            reconstructPath(cameFrom);
            status = Status::FoundPath;
            return;
        }

        for (MapTile* neighbor : map->getNeighbors(currentTile)) {
            int newCost = currentCost + cost;
            if (costMap.find(neighbor) == costMap.end() || newCost < costMap[neighbor]) {
                costMap[neighbor] = newCost;
                pq.emplace(newCost, neighbor);
                cameFrom[neighbor] = currentTile;
            }
        }
    }

    status = Status::NoPath;
}

std::vector<MapTile *>& DijkstraPathfinding::getFoundPath() {
    return path;
}

std::string DijkstraPathfinding::getAlgorithmName() const {
    return "Dijkstra";
}

void reconstructPath(std::unordered_map<MapTile*, MapTile*>& cameFrom) {
    path.clear();
    MapTile* current = target;
    while (current != nullptr && current != start) {
        path.push_back(current);
        current = cameFrom[current];
    }
    if (current == start) {
        path.push_back(start);
        std::reverse(path.begin(), path.end());
    } else {
        path.clear();
    }
}