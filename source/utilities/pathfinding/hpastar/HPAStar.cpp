#include "HPAStar.h"

HPAStar::~DijkstraPathfinding() {

}

void HPAStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    buildClusters(10);
    computeClusterEntrances();
    buildAbstractGraph();
}

void HPAStar::execute() {
    if (!map || !start || !target) {
        status = Status::NoPath;
        return;
    }

    int startClusterId = getClusterIdForTile(start);
    int targetClusterId = getClusterIdForTile(target);

    if (startClusterId == targetClusterId) {
        finalPath = executeAStarInCluster(start, target);
        return;
    }

    Cluster& startCluster = clusters[startClusterId];
    Cluster& targetCluster = clusters[targetClusterId];


}

void HPAStar::executeAStarInCluster(MapTile* localStart, MapTile* localTarget) {
    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    PathRequest pathRequest = generatePathRequest(localStart, localTarget, 1, true, "A*");

    requestGUID = mediator->handlePathRequest(pathRequest, *map);

    auto finalPath = astar.getFoundPath();
    auto status = (finalPath.empty()) ? Status::NoPath : Status::FoundPath;

    return (status, finalPath);
}

std::vector<MapTile *>& HPAStar::getFoundPath() {
    return path;
}

std::string HPAStar::getAlgorithmName() const {
    return "HPA*";
}

void HPAStar::buildClusters(int clusterSize) {
    clusters.clear();

    int mapWidth = map->getWidth();
    int mapHeight = map->getHeight();
    int clusterId = 0;

    for (int y = 0; y < mapHeight; y += clusterSize) {
        for (int x = 0; x < mapWidth; x += clusterSize) {
            Cluster cl;
            cl.id = clusterId++;
            cl.startX = x;
            cl.startY = y;
            cl.endX = std::min(x + clusterSize - 1, mapWidth - 1);
            cl.endY = std::min(y + clusterSize - 1, mapHeight - 1);
            clusters.push_back(cl);
        }
    }
}

void HPAStar::computeClusterEntrances() {
    for (Cluster& cl : clusters) {
        // Górna krawędź:
        if (cl.startY > 0) {
            addEdgeTiles(cl, true, cl.startY, cl.startY - 1, cl.startX, cl.endX);
        }
        // Dolna krawędź:
        if (cl.endY < map->getHeight() - 1) {
            addEdgeTiles(cl, true, cl.endY, cl.endY + 1, cl.startX, cl.endX);
        }
        // Lewa krawędź:
        if (cl.startX > 0) {
            addEdgeTiles(cl, false, cl.startX, cl.startX - 1, cl.startY, cl.endY);
        }
        // Prawa krawędź:
        if (cl.endX < map->getWidth() - 1) {
            addEdgeTiles(cl, false, cl.endX, cl.endX + 1, cl.startY, cl.endY);
        }
    }
}

// Funkcja pomocnicza – sprawdza daną krawędź klastra i dodaje kafelki wejściowe, jeśli są przechodzalne.
void HPAStar::addEdgeTiles(Cluster &cl, bool horizontal, int fixed, int neighborFixed, int startPos, int endPos) {
    for (int pos = startPos; pos <= endPos; ++pos) {
        // Dla krawędzi poziomych iterujemy po x, dla pionowych po y.
        MapTile* tile = horizontal ? map->getTileAt(pos, fixed) : map->getTileAt(fixed, pos);
        if (tile && tile->walkable) {
            MapTile* neighbor = horizontal ? map->getTileAt(pos, neighborFixed) : map->getTileAt(neighborFixed, pos);
            if (neighbor && neighbor->walkable) {
                cl.entrances.push_back(tile);
            }
        }
    }
}

void HPAStar::buildAbstractGraph() {

 }