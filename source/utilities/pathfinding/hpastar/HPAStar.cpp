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

    generateClusters();
    buildAbstractGraph(); // Budowanie grafu abstrakcyjnego na podstawie klastrów
}

// --------------------------------------------------------------------------
// Metoda execute – główna metoda wykonania algorytmu HPA*.
// 1. Znajdujemy klaster, do którego należy punkt startowy oraz cel.
// 2. Obliczamy abstrakcyjną ścieżkę między tymi klastrami.
// 3. Uszczegóławiamy (refine) abstrakcyjną ścieżkę, wykorzystując A* dla poszczególnych segmentów.
// --------------------------------------------------------------------------
void HPAStar::execute() {
    if (!map || !start || !target) {
        status = Status::NoPath;
        return;
    }

    // Znajdź klaster, w którym znajduje się punkt startowy
    Cluster* startCluster = getClusterContainingTile(*start);
    // Znajdź klaster, w którym znajduje się punkt docelowy
    Cluster* targetCluster = getClusterContainingTile(*target);

    // Jeśli nie udało się odnaleźć klastra dla któregokolwiek z punktów, nie można wyznaczyć ścieżki
    if (!startCluster || !targetCluster) {
        status = NoPath;
        return;
    }

    // Obliczamy abstrakcyjną ścieżkę między klastrem startowym a docelowym.
    std::vector<AbstractNode> abstractPath = computeAbstractPath(startCluster, targetCluster);
    if (abstractPath.empty()) {
        status = NoPath;
        return;
    }

    // Uszczegóławiamy abstrakcyjną ścieżkę do ścieżki szczegółowej.
    if (!refinePath(abstractPath)) {
        status = NoPath;
        return;
    }

    // Jeśli wszystko się powiodło, ustawiamy status na FoundPath.
    status = FoundPath;
}

std::vector<MapTile *>& HPAStar::getFoundPath() {
    return path;
}

std::string HPAStar::getAlgorithmName() const {
    return "HPA*";
}

// --------------------------------------------------------------------------
// Metoda generateClusters – dzieli mapę na klastery o stałym rozmiarze.
// Dla każdego klastra zbierane są wszystkie kafelki, a następnie określane
// są kafelki graniczne (na obrzeżach klastra).
// --------------------------------------------------------------------------
void HPAStarPathfinding::generateClusters() {
    // Zakładamy, że mapa posiada metody getWidth() i getHeight()
    int mapWidth = map->getWidth();
    int mapHeight = map->getHeight();

    // Iterujemy po mapie, przesuwając się co clusterSize pikseli/kafelków
    for (int y = 0; y < mapHeight; y += clusterSize) {
        for (int x = 0; x < mapWidth; x += clusterSize) {
            Cluster cluster;
            cluster.clusterX = x / clusterSize;
            cluster.clusterY = y / clusterSize;

            // Zbieramy wszystkie kafelki należące do danego klastra
            for (int j = y; j < y + clusterSize && j < mapHeight; ++j) {
                for (int i = x; i < x + clusterSize && i < mapWidth; ++i) {
                    MapTile* tile = map->getTile(i, j);
                    if (tile) {
                        cluster.tiles.push_back(tile);
                    }
                }
            }

            // Określamy, które kafelki są na granicy klastra
            for (MapTile* tile : cluster.tiles) {
                if (isBorderTile(*tile, cluster, clusterSize)) {
                    cluster.borderTiles.push_back(tile);
                }
            }

            clusters.push_back(cluster);
        }
    }
}

// --------------------------------------------------------------------------
// Metoda isBorderTile – sprawdza, czy dany kafelek należy do granicy klastra.
// Przyjmuje pozycję kafelka (metody getX() i getY() muszą być dostępne w MapTile)
// oraz oblicza, czy kafelek leży na obrzeżu (tj. w pierwszym lub ostatnim wierszu/kolumnie klastra).
// --------------------------------------------------------------------------
bool HPAStarPathfinding::isBorderTile(MapTile& tile, const Cluster& cluster, int clusterSize) {
    int tileX = tile.getX();
    int tileY = tile.getY();

    // Wyznaczamy lewy-górny róg klastra
    int startX = cluster.clusterX * clusterSize;
    int startY = cluster.clusterY * clusterSize;

    // Kafelek jest na granicy, gdy jego współrzędne odpowiadają krawędziom klastra
    if (tileX == startX || tileY == startY ||
        tileX == startX + clusterSize - 1 || tileY == startY + clusterSize - 1) {
        return true;
        }
    return false;
}

// --------------------------------------------------------------------------
// Metoda buildAbstractGraph – buduje graf abstrakcyjny łączący klastry.
// Tym razem przy próbie utworzenia połączenia między dwoma klastrami sprawdzamy:
// 1. Czy na odpowiedniej krawędzi danego klastra istnieje kafelek, który jest przechodni.
// 2. Czy w sąsiadującym klastrze na odpowiadającej krawędzi również istnieje przechodni kafelek,
//    przy czym obie pozycje muszą być sąsiadujące (różnica współrzędnych mniejsza lub równa 1).
// Dzięki temu mamy pewność, że między klastrami istnieje rzeczywiste przejście.
// --------------------------------------------------------------------------
void HPAStarPathfinding::buildAbstractGraph() {
    // Obliczamy liczbę klastrów w poziomie i pionie
    int numClustersX = map->getWidth() / clusterSize + (map->getWidth() % clusterSize ? 1 : 0);
    int numClustersY = map->getHeight() / clusterSize + (map->getHeight() % clusterSize ? 1 : 0);

    // Iterujemy po wszystkich klastrach
    for (Cluster& cluster : clusters) {
        // Wyznaczamy indeks klastra (przyjmujemy, że klastry są ułożone wierszami)
        int clusterIndex = cluster.clusterY * numClustersX + cluster.clusterX;

        // -----------------------------
        // Połączenie z lewym sąsiadem
        if (cluster.clusterX > 0) {
            int neighborIndex = clusterIndex - 1;
            Cluster& neighbor = clusters[neighborIndex];
            bool connectionFound = false;
            MapTile* fromTile = nullptr;
            MapTile* toTile = nullptr;
            // Szukamy w bieżącym klastrze kafelka po lewej krawędzi
            for (MapTile* tile : cluster.borderTiles) {
                if (tile->getX() == cluster.clusterX * clusterSize && tile->IsWalkable()) {
                    // W sąsiadującym klastrze szukamy kafelka na prawej krawędzi
                    for (MapTile* neighborTile : neighbor.borderTiles) {
                        if (neighborTile->getX() == neighbor.clusterX * clusterSize + clusterSize - 1 &&
                            neighborTile->IsWalkable()) {
                            // Sprawdzamy, czy kafelki są sąsiadujące (różnica współrzędnych <= 1)
                            if (std::abs(tile->getY() - neighborTile->getY()) <= 1) {
                                fromTile = tile;
                                toTile = neighborTile;
                                connectionFound = true;
                                break;
                            }
                        }
                    }
                }
                if (connectionFound)
                    break;
            }
            if (connectionFound) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = fromTile;
                connection.toTile = toTile;
                clusterConnections.push_back(connection);
            }
        }

        // -----------------------------
        // Połączenie z prawym sąsiadem
        if (cluster.clusterX < numClustersX - 1) {
            int neighborIndex = clusterIndex + 1;
            Cluster& neighbor = clusters[neighborIndex];
            bool connectionFound = false;
            MapTile* fromTile = nullptr;
            MapTile* toTile = nullptr;
            // Szukamy kafelka na prawej krawędzi bieżącego klastra
            for (MapTile* tile : cluster.borderTiles) {
                if (tile->getX() == cluster.clusterX * clusterSize + clusterSize - 1 && tile->IsWalkable()) {
                    // W sąsiadującym klastrze szukamy kafelka na lewej krawędzi
                    for (MapTile* neighborTile : neighbor.borderTiles) {
                        if (neighborTile->getX() == neighbor.clusterX * clusterSize && neighborTile->IsWalkable()) {
                            if (std::abs(tile->getY() - neighborTile->getY()) <= 1) {
                                fromTile = tile;
                                toTile = neighborTile;
                                connectionFound = true;
                                break;
                            }
                        }
                    }
                }
                if (connectionFound)
                    break;
            }
            if (connectionFound) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = fromTile;
                connection.toTile = toTile;
                clusterConnections.push_back(connection);
            }
        }

        // -----------------------------
        // Połączenie z górnym sąsiadem
        if (cluster.clusterY > 0) {
            int neighborIndex = clusterIndex - numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            bool connectionFound = false;
            MapTile* fromTile = nullptr;
            MapTile* toTile = nullptr;
            // Szukamy kafelka na górnej krawędzi bieżącego klastra
            for (MapTile* tile : cluster.borderTiles) {
                if (tile->getY() == cluster.clusterY * clusterSize && tile->IsWalkable()) {
                    // W sąsiadującym klastrze szukamy kafelka na dolnej krawędzi
                    for (MapTile* neighborTile : neighbor.borderTiles) {
                        if (neighborTile->getY() == neighbor.clusterY * clusterSize + clusterSize - 1 &&
                            neighborTile->IsWalkable()) {
                            if (std::abs(tile->getX() - neighborTile->getX()) <= 1) {
                                fromTile = tile;
                                toTile = neighborTile;
                                connectionFound = true;
                                break;
                            }
                        }
                    }
                }
                if (connectionFound)
                    break;
            }
            if (connectionFound) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = fromTile;
                connection.toTile = toTile;
                clusterConnections.push_back(connection);
            }
        }

        // -----------------------------
        // Połączenie z dolnym sąsiadem
        if (cluster.clusterY < numClustersY - 1) {
            int neighborIndex = clusterIndex + numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            bool connectionFound = false;
            MapTile* fromTile = nullptr;
            MapTile* toTile = nullptr;
            // Szukamy kafelka na dolnej krawędzi bieżącego klastra
            for (MapTile* tile : cluster.borderTiles) {
                if (tile->getY() == cluster.clusterY * clusterSize + clusterSize - 1 && tile->IsWalkable()) {
                    // W sąsiadującym klastrze szukamy kafelka na górnej krawędzi
                    for (MapTile* neighborTile : neighbor.borderTiles) {
                        if (neighborTile->getY() == neighbor.clusterY * clusterSize && neighborTile->IsWalkable()) {
                            if (std::abs(tile->getX() - neighborTile->getX()) <= 1) {
                                fromTile = tile;
                                toTile = neighborTile;
                                connectionFound = true;
                                break;
                            }
                        }
                    }
                }
                if (connectionFound)
                    break;
            }
            if (connectionFound) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = fromTile;
                connection.toTile = toTile;
                clusterConnections.push_back(connection);
            }
        }
    }
}

// --------------------------------------------------------------------------
// Metoda getClusterContainingTile – wyszukuje klaster, do którego należy dany kafelek.
// Na podstawie pozycji kafelka oblicza się, w którym klastrze powinien się on znajdować.
// --------------------------------------------------------------------------
HPAStarPathfinding::Cluster* HPAStarPathfinding::getClusterContainingTile(MapTile& tile) {
    int tileX = tile.getX();
    int tileY = tile.getY();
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

// --------------------------------------------------------------------------
// Metoda computeAbstractPath – wyznacza abstrakcyjną ścieżkę między klastrem
// startowym a docelowym przy użyciu algorytmu A* działającego na grafie
// utworzonym z klastrów i ich połączeń.
// Tym razem nie ograniczamy się do "start- cel", tylko wykonujemy pełne wyszukiwanie
// w grafie abstrakcyjnym.
// --------------------------------------------------------------------------
std::vector<HPAStarPathfinding::AbstractNode> HPAStarPathfinding::computeAbstractPath(Cluster* startCluster, Cluster* targetCluster) {
    // Struktura pomocnicza wykorzystywana przez algorytm A* w abstrakcyjnym grafie
    struct SearchNode {
        Cluster* cluster;          // Wskaźnik do klastra
        MapTile* connectionTile;   // Wybrany kafelek wejścia/dołączenia do klastra
        int gCost;                 // Koszt od startu do tego węzła
        int hCost;                 // Heurystyka (szacowany koszt do celu)
        int fCost;                 // Suma gCost + hCost
        SearchNode* parent;        // Wskaźnik do rodzica, służący do rekonstrukcji ścieżki
    };

    // Heurystyka – używamy tutaj Manhattan distance między indeksami klastrów
    auto heuristic = [=](Cluster* a, Cluster* b) -> int {
        int dx = std::abs(a->clusterX - b->clusterX);
        int dy = std::abs(a->clusterY - b->clusterY);
        return dx + dy;
    };

    std::vector<SearchNode*> openList;
    std::vector<SearchNode*> closedList;

    // Tworzymy węzeł początkowy
    SearchNode* startNode = new SearchNode();
    startNode->cluster = startCluster;
    // Dla pierwszego klastra jako punkt wejścia używamy kafelka startowego
    startNode->connectionTile = start;
    startNode->gCost = 0;
    startNode->hCost = heuristic(startCluster, targetCluster);
    startNode->fCost = startNode->gCost + startNode->hCost;
    startNode->parent = nullptr;
    openList.push_back(startNode);

    SearchNode* targetNode = nullptr;

    // Pętla A*
    while (!openList.empty()) {
        // Wybieramy węzeł z najniższym fCost
        auto currentIt = openList.begin();
        SearchNode* current = *currentIt;
        for (auto it = openList.begin(); it != openList.end(); ++it) {
            if ((*it)->fCost < current->fCost ||
                ((*it)->fCost == current->fCost && (*it)->hCost < current->hCost)) {
                current = *it;
                currentIt = it;
            }
        }

        // Usuwamy bieżący węzeł z openList i dodajemy do closedList
        openList.erase(currentIt);
        closedList.push_back(current);

        // Jeśli dotarliśmy do klastra docelowego, kończymy wyszukiwanie
        if (current->cluster == targetCluster) {
            targetNode = current;
            break;
        }

        // Dla danego klastra przeglądamy wszystkie połączenia (w obie strony)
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
            else {
                continue; // Połączenie nie dotyczy bieżącego klastra
            }

            // Jeśli sąsiad został już odwiedzony, pomijamy go
            bool inClosed = false;
            for (auto node : closedList) {
                if (node->cluster == neighborCluster) {
                    inClosed = true;
                    break;
                }
            }
            if (inClosed)
                continue;

            // Załóżmy koszt przejścia równy 1 – (można rozszerzyć o rzeczywistą odległość)
            int tentativeGCost = current->gCost + 1;

            // Sprawdzamy, czy sąsiad jest już w openList
            SearchNode* neighborNode = nullptr;
            for (auto node : openList) {
                if (node->cluster == neighborCluster) {
                    neighborNode = node;
                    break;
                }
            }
            if (neighborNode == nullptr) {
                // Jeśli nie ma – tworzymy nowy węzeł
                neighborNode = new SearchNode();
                neighborNode->cluster = neighborCluster;
                neighborNode->connectionTile = candidateTile;
                neighborNode->gCost = tentativeGCost;
                neighborNode->hCost = heuristic(neighborCluster, targetCluster);
                neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
                neighborNode->parent = current;
                openList.push_back(neighborNode);
            }
            else if (tentativeGCost < neighborNode->gCost) {
                // Jeśli znaleziono lepszą ścieżkę – aktualizujemy węzeł
                neighborNode->gCost = tentativeGCost;
                neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
                neighborNode->parent = current;
                neighborNode->connectionTile = candidateTile;
            }
        }
    }

    // Rekonstrukcja ścieżki (jeśli znaleziono rozwiązanie)
    std::vector<AbstractNode> abstractPath;
    if (targetNode == nullptr) {
        // Nie znaleziono ścieżki – sprzątamy i zwracamy pusty wektor
        for (auto node : openList) delete node;
        for (auto node : closedList) delete node;
        return abstractPath;
    }

    // Odtwarzamy ścieżkę, cofając się od węzła docelowego do startowego
    std::vector<SearchNode*> reversedPath;
    SearchNode* current = targetNode;
    while (current != nullptr) {
        reversedPath.push_back(current);
        current = current->parent;
    }
    // Odwracamy – mamy ścieżkę od startu do celu
    std::vector<SearchNode*> pathNodes(reversedPath.rbegin(), reversedPath.rend());

    // Tworzymy wektor abstrakcyjnych węzłów na podstawie znalezionej ścieżki
    for (auto node : pathNodes) {
        AbstractNode abstractNode;
        abstractNode.cluster = node->cluster;
        // Dla pierwszego i ostatniego węzła ustalamy dokładne kafelki start i target
        if (node == pathNodes.front())
            abstractNode.connectionTile = start;
        else if (node == pathNodes.back())
            abstractNode.connectionTile = target;
        else
            abstractNode.connectionTile = node->connectionTile;
        abstractPath.push_back(abstractNode);
    }

    // Sprzątamy pamięć – usuwamy wszystkie tymczasowe węzły
    for (auto node : openList) delete node;
    for (auto node : closedList) delete node;

    return abstractPath;
}

// --------------------------------------------------------------------------
// Metoda refinePath – uszczegóławia abstrakcyjną ścieżkę do pełnej, szczegółowej ścieżki.
// Dla każdego segmentu (pomiędzy kolejnymi węzłami abstrakcyjnymi) wywołujemy gotowy
// algorytm A* (przez mediator), aby uzyskać dokładną ścieżkę pomiędzy punktami połączenia.
// Jeśli którykolwiek segment nie może zostać obliczony, zwracamy false.
// --------------------------------------------------------------------------
bool HPAStarPathfinding::refinePath(const std::vector<AbstractNode>& abstractPath) {
    if (abstractPath.size() < 2)
        return false;

    std::vector<MapTile*> refinedPath;
    // Pobieramy instancję mediator’a odpowiedzialnego za wywołanie A*.
    PathfindingMediator* mediator = PathfindingMediator::getInstance();

    // Dla każdego segmentu ścieżki (kolejne pary punktów) wykonujemy:
    for (size_t i = 0; i < abstractPath.size() - 1; ++i) {
        MapTile* segmentStart = abstractPath[i].connectionTile;
        MapTile* segmentTarget = abstractPath[i+1].connectionTile;

        // Generujemy żądanie wyznaczenia ścieżki przy użyciu A*
        PathRequest pathRequest = generatePathRequest(segmentStart, segmentTarget, cost, true, "A*");
        mediator->handlePathRequest(pathRequest, *map, true);

        // Jeśli A* nie znalazł ścieżki, przerywamy refinement
        if (pathRequest.getStatus() == Status::NoPath) {
            return false;
        }

        std::vector<MapTile*> segmentPath = pathRequest.getFoundPath();

        // Łączymy kolejne segmenty ścieżki – unikamy duplikacji kafelka łączącego (ostatni kafelek poprzedniego segmentu = pierwszy bieżącego)
        if (!refinedPath.empty() && !segmentPath.empty() && refinedPath.back() == segmentPath.front()) {
            segmentPath.erase(segmentPath.begin());
        }
        refinedPath.insert(refinedPath.end(), segmentPath.begin(), segmentPath.end());
    }

    // Zapisujemy wyznaczoną ścieżkę do zmiennej członkowskiej path
    path = refinedPath;
    return true;
}