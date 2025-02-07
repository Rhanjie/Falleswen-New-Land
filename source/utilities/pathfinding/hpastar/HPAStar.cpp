#include "HPAStar.h"

HPAStar::~HPAStar() {
    for (AbstractNode* node : abstractNodes) {
        delete node;
    }
    abstractNodes.clear();
}

void HPAStar::initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) {
    this->id = id;
    this->map = &map;

    this->setStart(newStart);
    this->setTarget(newTarget);

    buildClusters(10);
    computeClusterEntrances();
}

void HPAStar::execute() {
    if (!map || !start || !target) {
        status = Status::NoPath;
        return;
    }

    int startClusterId = getClusterIdForTile(start);
    int targetClusterId = getClusterIdForTile(target);

    if (startClusterId == targetClusterId) {
        path = executeAStarInCluster(start, target);
        return;
    }

    Cluster& startCluster = clusters[startClusterId];
    Cluster& targetCluster = clusters[targetClusterId];

    buildAbstractGraph();

    // 2. Dla klastra startowego – zbieramy węzły abstrakcyjne (wejścia) oraz ścieżki lokalne od startu do wejścia
    std::vector<AbstractNode*> startAbstractNodes;
    std::vector<float> startAbstractCosts;
    std::vector<std::vector<MapTile*>> startLocalPaths;
    for (AbstractNode* node : abstractNodes) {
        if (node->clusterIds.count(startClusterId) > 0) {
            std::vector<MapTile*> localPath = executeAStarInCluster(start, node->tile);
            if (!localPath.empty()) {
                startAbstractNodes.push_back(node);
                startAbstractCosts.push_back(computePathCost(localPath));
                startLocalPaths.push_back(localPath);
            }
        }
    }

    // 3. Dla klastra docelowego – zbieramy węzły abstrakcyjne oraz ścieżki lokalne od wejścia do celu
    std::vector<AbstractNode*> targetAbstractNodes;
    std::vector<std::vector<MapTile*>> targetLocalPaths;
    for (AbstractNode* node : abstractNodes) {
        if (node->clusterIds.count(targetClusterId) > 0) {
            std::vector<MapTile*> localPath = executeAStarInCluster(node->tile, target);
            if (!localPath.empty()) {
                targetAbstractNodes.push_back(node);
                targetLocalPaths.push_back(localPath);
            }
        }
    }

    // Jeśli nie znaleziono żadnych wejść – nie da się wyznaczyć ścieżki
    if (startAbstractNodes.empty() || targetAbstractNodes.empty()) {
        status = Status::NoPath;
        return;
    }

    // 4. Wyszukiwanie A* w grafie abstrakcyjnym – łączymy wejścia startowe z docelowymi
    std::vector<AbstractNode*> abstractPath = abstractAStar(startAbstractNodes, startAbstractCosts, targetAbstractNodes);
    if (abstractPath.empty()) {
        status = Status::NoPath;
        return;
    }

    // 5. Rekonstrukcja pełnej ścieżki:
    //    a) Ścieżka lokalna od punktu startowego do pierwszego węzła grafu abstrakcyjnego
    std::vector<MapTile*> fullPath;
    for (size_t i = 0; i < startAbstractNodes.size(); ++i) {
        if (startAbstractNodes[i] == abstractPath.front()) {
            fullPath.insert(fullPath.end(), startLocalPaths[i].begin(), startLocalPaths[i].end());
            break;
        }
    }
    //    b) Kolejne węzły – ponieważ węzły grafu abstrakcyjnego sąsiadują (mają bezpośrednie połączenie), wystarczy dodać ich kafelki
    for (size_t i = 1; i < abstractPath.size(); ++i) {
        // Unikamy duplikacji – jeśli ostatni kafelek pełnej ścieżki jest równy kafelkowi bieżącego węzła, pomijamy go
        if (fullPath.empty() || fullPath.back() != abstractPath[i]->tile)
            fullPath.push_back(abstractPath[i]->tile);
    }
    //    c) Ścieżka lokalna od ostatniego węzła do punktu docelowego
    for (size_t i = 0; i < targetAbstractNodes.size(); ++i) {
        if (targetAbstractNodes[i] == abstractPath.back()) {
            std::vector<MapTile*>& localPath = targetLocalPaths[i];
            // Pomijamy pierwszy element, jeśli jest taki sam jak ostatni węzeł z grafu
            if (!localPath.empty() && localPath.front() == abstractPath.back()->tile)
                fullPath.insert(fullPath.end(), localPath.begin() + 1, localPath.end());
            else
                fullPath.insert(fullPath.end(), localPath.begin(), localPath.end());
            break;
        }
    }

    path = fullPath;
}

std::vector<MapTile*>& HPAStar::executeAStarInCluster(MapTile* localStart, MapTile* localTarget) {
    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    PathRequest pathRequest = generatePathRequest(localStart, localTarget, 1, true, "A*");

    requestGUID = mediator->handlePathRequest(pathRequest, *map, true);

    if (pathRequest.getStatus() == Status::NoPath)
        return std::vector<MapTile*>();

    return pathRequest.getFoundPath();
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
            Cluster cluster;
            cluster.id = clusterId++;
            cluster.startX = x;
            cluster.startY = y;
            cluster.endX = std::min(x + clusterSize - 1, mapWidth - 1);
            cluster.endY = std::min(y + clusterSize - 1, mapHeight - 1);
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
void HPAStar::addEdgeTiles(Cluster &cluster, bool horizontal, int fixed, int neighborFixed, int startPos, int endPos) {
    for (int pos = startPos; pos <= endPos; ++pos) {
        // Dla krawędzi poziomych iterujemy po x, dla pionowych po y.
        MapTile* tile = horizontal
            ? map->getTileAt(pos, fixed)
            : map->getTileAt(fixed, pos);

        bool isTileWalkable = tile->isWalkable() && (tile->object == nullptr || tile->object->isWalkable())

        if (tile && tile->walkable) {
            MapTile* neighbor = horizontal
                ? map->getTileAt(pos, neighborFixed)
                : map->getTileAt(neighborFixed, pos);

            if (neighbor == nullptr)
                continue;

            bool isNeighborWalkable = neighbor->isWalkable() && (neighbor->object == nullptr || neighbor->object->isWalkable())
            if (isNeighborWalkable) {
                cluster.entrances.push_back(tile);
            }
        }
    }
}

void HPAStar::buildAbstractGraph() {
    for (AbstractNode* node : abstractNodes) {
        delete node;
    }

    // Mapowanie kafelek -> AbstractNode, aby uniknąć duplikatów (ten sam kafelek, jeśli pojawi się jako wejście w kilku klastrach)
    std::unordered_map<MapTile*, AbstractNode*> nodeMap;

    // Dla każdego klastra – dodaj każde wejście do grafu
    for (const Cluster& cl : clusters) {
        for (MapTile* tile : cl.entrances) {
            if (nodeMap.find(tile) == nodeMap.end()) {
                AbstractNode* node = new AbstractNode();
                node->tile = tile;
                node->clusterIds.insert(cl.id);
                nodeMap[tile] = node;
                abstractNodes.push_back(node);
            } else {
                nodeMap[tile]->clusterIds.insert(cl.id);
            }
        }
    }

    // Dla każdego utworzonego węzła sprawdzamy sąsiednie kafelki (4 kierunki)
    std::vector<std::pair<int, int>> directions = { {0,-1}, {0,1}, {-1,0}, {1,0} };
    for (AbstractNode* node : abstractNodes) {
        int x = node->tile->x; //tile position on map
        int y = node->tile->y;

        for (const auto& d : directions) {
            int nx = x + d.first;
            int ny = y + d.second;

            MapTile* neighborTile = map->getTileAt(nx, ny);
            if (neighborTile == nullptr)
                continue;

            bool foundNeighborTile = nodeMap.find(neighborTile) != nodeMap.end();
            if (foundNeighborTile) {
                AbstractNode* neighborNode = nodeMap[neighborTile];
                // Zakładamy koszt 1 dla sąsiednich kafelków
                float cost = 1.0f;
                // Dodajemy krawędź, jeśli jeszcze nie została dodana
                bool exists = false;
                for (const auto& p : node->neighbors) {
                    if (p.first == neighborNode) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    node->neighbors.push_back(neighborNode);
                }
            }
        }
    }
 }

 std::vector<AbstractNode*> HPAStar::abstractAStar(const std::vector<AbstractNode*>& startNodes,
                                                  const std::vector<float>& startCosts,
                                                  const std::vector<AbstractNode*>& goalNodes) {
    // Struktura zapisu rekordu dla węzła w kolejce
    struct NodeRecord {
        AbstractNode* node;
        float costSoFar;
        float estimatedTotalCost;
        AbstractNode* parent;
    };
    auto cmp = [](const NodeRecord& a, const NodeRecord& b) {
        return a.estimatedTotalCost > b.estimatedTotalCost;
    };
    std::priority_queue<NodeRecord, std::vector<NodeRecord>, decltype(cmp)> open(cmp);
    std::unordered_map<AbstractNode*, float> costSoFar;
    std::unordered_map<AbstractNode*, AbstractNode*> cameFrom;

    // Inicjalizacja – dodajemy wszystkie węzły startowe
    for (size_t i = 0; i < startNodes.size(); ++i) {
        AbstractNode* s = startNodes[i];
        float cost = startCosts[i];
        // Używamy heurystyki – tutaj przyjmujemy pierwszy węzeł docelowy jako reprezentanta (można też uśrednić)
        float h = heuristic(s->tile, goalNodes.front()->tile);
        open.push({ s, cost, cost + h, nullptr });
        costSoFar[s] = cost;
    }

    AbstractNode* goalFound = nullptr;
    while (!open.empty()) {
        NodeRecord current = open.top();
        open.pop();

        // Jeśli bieżący węzeł należy do zbioru węzłów docelowych – zakończ wyszukiwanie
        if (std::find(goalNodes.begin(), goalNodes.end(), current.node) != goalNodes.end()) {
            goalFound = current.node;
            cameFrom[current.node] = current.parent;
            break;
        }

        // Przegląd sąsiadów
        for (auto& neighborPair : current.node->neighbors) {
            AbstractNode* neighbor = neighborPair.first;
            float newCost = current.costSoFar + neighborPair.second;
            if (!costSoFar.count(neighbor) || newCost < costSoFar[neighbor]) {
                costSoFar[neighbor] = newCost;
                float h = heuristic(neighbor->tile, goalNodes.front()->tile);
                float priority = newCost + h;
                open.push({ neighbor, newCost, priority, current.node });
                cameFrom[neighbor] = current.node;
            }
        }
    }

    if (!goalFound)
        return std::vector<AbstractNode*>();

    // Rekonstrukcja ścieżki – od celu do startu
    std::vector<AbstractNode*> abstractPath;
    AbstractNode* current = goalFound;
    while (current) {
        abstractPath.push_back(current);
        current = cameFrom[current];
    }
    std::reverse(abstractPath.begin(), abstractPath.end());
    return abstractPath;
}