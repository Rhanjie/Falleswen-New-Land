#include "HPAStar.h"
#include "../PathfindingMediator.h"
#include "../../../maps/Map.h"
#include "../../../maps/tiles/MapTile.h"

HPAStar::~HPAStar() {

}

void HPAStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    generateClusters();
    buildAbstractGraph();
}

void HPAStar::execute() {
    if (start == nullptr || target == nullptr || status != IPathfinding::Working) {
        status = Status::NoPath;
        return;
    }

    Cluster* startCluster = getClusterContainingTile(*start);
    Cluster* targetCluster = getClusterContainingTile(*target);

    if (startCluster == nullptr || targetCluster == nullptr) {
        status = NoPath;
        return;
    }

    if (startCluster == targetCluster) {
        auto foundPath = findAStarPathBetweenTiles(start, target);
        if (foundPath != nullptr) {
            path = *foundPath;
            status = Status::FoundPath;
        }

        else status = Status::NoPath;

        return;
    }

    std::vector<AbstractNode> abstractPath = computeAbstractPath(startCluster, targetCluster);
    if (abstractPath.empty()) {
        status = NoPath;
        return;
    }

    if (!refinePath(abstractPath)) {
        status = NoPath;
        return;
    }

    status = FoundPath;
}

std::vector<MapTile *>& HPAStar::getFoundPath(MapTile* startTile) {
    //TODO: Allow to use another source point if they are in the same cluster
    if (startTile != start)
        throw std::runtime_error("Wrong source point! Path was generated for another source. This is not supported");

    for (auto tile : path) {
        tile->setColor(sf::Color(255, 255, 0));
    }

    return path;
}

std::string HPAStar::getAlgorithmName() const {
    return "HPA*";
}

void HPAStar::generateClusters() {
    int mapWidth = map->getMapSize().x;
    int mapHeight = map->getMapSize().y;

    for (int y = 0; y < mapHeight; y += clusterSize) {
        for (int x = 0; x < mapWidth; x += clusterSize) {
            Cluster cluster;
            cluster.clusterX = x / clusterSize;
            cluster.clusterY = y / clusterSize;

            for (int j = y; j < y + clusterSize && j < mapHeight; ++j) {
                for (int i = x; i < x + clusterSize && i < mapWidth; ++i) {
                    int index = map->getIndexFromMapCoords(sf::Vector2i(i, j));

                    MapTile* tile = map->getTile(index);
                    if (tile != nullptr)
                        cluster.tiles.push_back(tile);
                }
            }

            for (MapTile* tile : cluster.tiles) {
                if (isBorderTile(*tile, cluster)) {
                    cluster.borderTiles.push_back(tile);
                }
            }

            clusters.push_back(cluster);
        }
    }
}

bool HPAStar::isBorderTile(MapTile& tile, const Cluster& cluster) {
    int index = tile.getIndex();
    int tileX = map->getMapCoordsFromIndex(index).x;
    int tileY = map->getMapCoordsFromIndex(index).y;

    int startX = cluster.clusterX * clusterSize;
    int startY = cluster.clusterY * clusterSize;

    return (tileX == startX ||
            tileY == startY ||
            tileX == startX + clusterSize - 1 ||
            tileY == startY + clusterSize - 1);
}

void HPAStar::buildAbstractGraph() {
    int mapWidth = map->getMapSize().x;
    int mapHeight = map->getMapSize().y;

    int numClustersX = mapWidth / clusterSize + (mapWidth % clusterSize ? 1 : 0);
    int numClustersY = mapHeight / clusterSize + (mapHeight % clusterSize ? 1 : 0);

    for (Cluster& cluster : clusters) {
        int clusterIndex = cluster.clusterY * numClustersX + cluster.clusterX;

        // Połączenie z lewym sąsiadem
        if (cluster.clusterX > 0) {
            int neighborIndex = clusterIndex - 1;
            Cluster& neighbor = clusters[neighborIndex];
            createClusterConnection(cluster, neighbor, clusterIndex, true); // Połączenie poziome
        }

        // Połączenie z prawym sąsiadem
        if (cluster.clusterX < numClustersX - 1) {
            int neighborIndex = clusterIndex + 1;
            Cluster& neighbor = clusters[neighborIndex];
            createClusterConnection(cluster, neighbor, clusterIndex, true); // Połączenie poziome
        }

        // Połączenie z górnym sąsiadem
        if (cluster.clusterY > 0) {
            int neighborIndex = clusterIndex - numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            createClusterConnection(cluster, neighbor, clusterIndex, false); // Połączenie pionowe
        }

        // Połączenie z dolnym sąsiadem
        if (cluster.clusterY < numClustersY - 1) {
            int neighborIndex = clusterIndex + numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            createClusterConnection(cluster, neighbor, clusterIndex, false); // Połączenie pionowe
        }
    }
}

bool HPAStar::createClusterConnection(Cluster& cluster, Cluster& neighbor, int clusterIndex, bool isHorizontal) {
    bool connectionFound = false;

    for (MapTile* tile : cluster.borderTiles) {
        int tileIndex = tile->getIndex();
        sf::Vector2i tileCoords = map->getMapCoordsFromIndex(tileIndex);
        bool isTileWalkable = tile->getState() == MapTile::NotCollision;

        if (isHorizontal) {
            if (isTileWalkable) {
                for (MapTile* neighborTile : neighbor.borderTiles) {
                    int neighborIndex = neighborTile->getIndex();
                    sf::Vector2i neighborCoords = map->getMapCoordsFromIndex(neighborIndex);
                    bool isNeighborWalkable = map->isPassageBetweenTiles(tile, neighborTile);

                    //TODO: Optimize it! Use only the same index in borderTiles as borderTiles' index
                    bool isNearestConnection = std::abs(tileCoords.y - neighborCoords.y) == 0 && std::abs(tileCoords.x - neighborCoords.x) == 1;
                    if (isNearestConnection && isNeighborWalkable) {
                        ClusterConnection connection = createClusterConnection(&cluster, &neighbor, tile, neighborTile);
                        clusterConnections.push_back(connection);
                        connectionFound = true;
                        break;
                    }
                }
            }

        } else {
            if (tileCoords.y == cluster.clusterY * clusterSize && isTileWalkable) {
                for (MapTile* neighborTile : neighbor.borderTiles) {
                    int neighborIndex = neighborTile->getIndex();
                    sf::Vector2i neighborCoords = map->getMapCoordsFromIndex(neighborIndex);
                    bool isNeighborWalkable = neighborTile->getState() == MapTile::NotCollision;

                    //TODO: Optimize it! Use only the same index in borderTiles as borderTiles' index
                    bool isNearestConnection = std::abs(tileCoords.x - neighborCoords.x) == 0 && std::abs(tileCoords.y - neighborCoords.y) == 1;
                    if (isNearestConnection && isNeighborWalkable) {
                        ClusterConnection connection = createClusterConnection(&cluster, &neighbor, tile, neighborTile);
                        clusterConnections.push_back(connection);
                        connectionFound = true;
                        break;
                    }
                }
            }
        }
    }

    return connectionFound;
}

ClusterConnection HPAStar::createClusterConnection(Cluster* cluster, Cluster* neighbor, MapTile* tile, MapTile* neighborTile) {
    ClusterConnection connection{};
    connection.from = cluster;
    connection.to = neighbor;
    connection.fromTile = tile;
    connection.toTile = neighborTile;

    return connection;
}

Cluster* HPAStar::getClusterContainingTile(MapTile& tile) {
    int index = tile.getIndex();
    int tileX = map->getMapCoordsFromIndex(index).x;
    int tileY = map->getMapCoordsFromIndex(index).y;

    int clusterX = tileX / clusterSize;
    int clusterY = tileY / clusterSize;

    // Przeszukujemy utworzone klastery i zwracamy ten o pasujących indeksach
    for (Cluster& cluster : clusters) {
        if (cluster.clusterX == clusterX && cluster.clusterY == clusterY) {
            return &cluster;
        }
    }

    return nullptr;
}

std::vector<AbstractNode> HPAStar::computeAbstractPath(Cluster* startCluster, Cluster* targetCluster) {
    std::vector<SearchNode*> openList;
    std::vector<SearchNode*> closedList;

    auto* startNode = new SearchNode();
    startNode->cluster = startCluster;
    startNode->connectionTile = start;
    startNode->gCost = 0;
    startNode->hCost = countClusterHeuristic(startCluster, targetCluster);
    startNode->totalCost = startNode->gCost + startNode->hCost;
    startNode->parent = nullptr;
    openList.push_back(startNode);

    SearchNode* targetNode = nullptr;
    int connectionLowestHeuristic = 0;

    while (!openList.empty()) {
        auto currentIt = openList.begin();
        SearchNode* current = *currentIt;
        for (auto it = openList.begin(); it != openList.end(); ++it) {
            if ((*it)->totalCost < current->totalCost ||
                ((*it)->totalCost == current->totalCost && (*it)->hCost < current->hCost)) {
                current = *it;
                currentIt = it;
            }
        }

        openList.erase(currentIt);
        closedList.push_back(current);

        if (current->cluster == targetCluster) {
            targetNode = current;
            break;
        }

        for (const auto& connection : clusterConnections) {
            Cluster* neighborCluster = nullptr;
            MapTile* candidateTile = nullptr;

            if (connection.from == current->cluster) {
                neighborCluster = connection.to;
                candidateTile = connection.toTile;
            }
            else if (connection.to == current->cluster) {
                neighborCluster = connection.from;
                candidateTile = connection.fromTile;
            }
            else continue;

            bool isNodeInClosedList = false;
            for (auto node : closedList) {
                if (node->cluster == neighborCluster) {
                    isNodeInClosedList = true;
                    break;
                }
            }
            if (isNodeInClosedList)
                continue;

            int tentativeGCost = current->gCost + cost;

            //TODO: Use DFS/BFS to check if there is passage between cluster
            //https://gamedev.stackexchange.com/questions/200052/how-to-identify-if-entrace-to-hpa-cluster-is-faulty

            SearchNode* neighborNode = nullptr;
            for (auto node : openList) {
                if (node->cluster == neighborCluster) {
                    neighborNode = node;
                    break;
                }
            }

            //TODO: Check if need to recalculate nearest cluster if previous ones in closed list are less effective

            int currentHeuristic = countHeuristic(candidateTile, target);

            if (neighborNode == nullptr) {
                neighborNode = new SearchNode();
                neighborNode->cluster = neighborCluster;
                neighborNode->connectionTile = candidateTile;
                neighborNode->gCost = tentativeGCost;
                neighborNode->hCost = countClusterHeuristic(neighborCluster, targetCluster);
                neighborNode->totalCost = neighborNode->gCost + neighborNode->hCost;
                neighborNode->parent = current;
                openList.push_back(neighborNode);

                connectionLowestHeuristic = currentHeuristic;
            }
            else {
                if (neighborNode->parent != current) {
                    connectionLowestHeuristic = currentHeuristic;
                    neighborNode->parent = current;
                    neighborNode->connectionTile = candidateTile;

                    neighborNode->gCost = tentativeGCost;
                    neighborNode->totalCost = neighborNode->gCost + neighborNode->hCost;
                }

                else if (connectionLowestHeuristic > currentHeuristic) {
                    connectionLowestHeuristic = currentHeuristic;
                    neighborNode->connectionTile = candidateTile;

                    neighborNode->gCost = tentativeGCost;
                    neighborNode->totalCost = neighborNode->gCost + neighborNode->hCost;
                }
            }
        }
    }

    std::vector<AbstractNode> abstractPath;
    if (targetNode == nullptr) {
        for (auto node : openList) delete node;
        for (auto node : closedList) delete node;
        return abstractPath;
    }

    std::vector<SearchNode*> pathNodes;
    SearchNode* current = targetNode;
    while (current != nullptr) {
        pathNodes.push_back(current);
        current = current->parent;
    }

    for (auto node : pathNodes) {
        AbstractNode abstractNode{};
        abstractNode.cluster = node->cluster;

        if (node == pathNodes.front())
            abstractNode.connectionTile = target;
        else if (node == pathNodes.back())
            abstractNode.connectionTile = start;
        else
            abstractNode.connectionTile = node->connectionTile;

        abstractPath.push_back(abstractNode);
    }

    for (auto node : openList) delete node;
    for (auto node : closedList) delete node;

    return abstractPath;
}

bool HPAStar::refinePath(const std::vector<AbstractNode>& abstractPath) {
    if (abstractPath.size() < 2) {
        throw std::invalid_argument("AbstractPath has less than 2 used clusters!");
    }

    std::vector<MapTile*> refinedPath;
    PathfindingMediator* mediator = PathfindingMediator::getInstance();

    for (size_t i = 0; i < abstractPath.size() - 1; ++i) {
        MapTile* segmentStart = abstractPath[i].connectionTile;
        MapTile* segmentTarget = abstractPath[i+1].connectionTile;
        std::vector<MapTile*>* segmentPath = findAStarPathBetweenTiles(segmentTarget, segmentStart);

        if (!refinedPath.empty() && !segmentPath->empty()) {
            if (refinedPath.back() == segmentPath->front()) {
                segmentPath->erase(segmentPath->begin());
            }
        }
        refinedPath.insert(refinedPath.end(), segmentPath->begin(), segmentPath->end());
    }

    path = refinedPath;
    return true;
}

std::vector<MapTile*>* HPAStar::findAStarPathBetweenTiles(MapTile* start,  MapTile* target) {
    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    PathRequest pathRequest = generateAStarPathRequest(start, target);
    std::string guid = mediator->handlePathRequest(pathRequest, *map, true);

    if (mediator->getRequestStatus(guid) == Status::NoPath)
        return nullptr;

    return mediator->getRequestResult(guid);
}

PathRequest HPAStar::generateAStarPathRequest(MapTile* start,  MapTile* target) {
    PathRequest pathRequest{};
    pathRequest.startNode = start;
    pathRequest.endNode = target;
    pathRequest.unitCount = 1;
    pathRequest.forceAlgorithm = true;
    pathRequest.algorithm = "A*";

    return pathRequest;
}

int HPAStar::countClusterHeuristic(Cluster* a, Cluster* b) {
    int dx = std::abs(a->clusterX - b->clusterX) * cost;
    int dy = std::abs(a->clusterY - b->clusterY) * cost;
    return dx + dy;
};

int HPAStar::countHeuristic(MapTile* start, MapTile* target) {
    sf::Vector2i startCoords = map->getMapCoordsFromIndex(start->getIndex());;
    sf::Vector2i targetCoords = map->getMapCoordsFromIndex(target->getIndex());;
    sf::Vector2i difference = targetCoords - startCoords;

    difference.x = abs(difference.x) * cost;
    difference.y = abs(difference.y) * cost;

    return difference.x + difference.y;
}