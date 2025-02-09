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

    if (startCluster == targetCluster) {
        auto foundPath = FindAStarPathBetweenTiles(start, target);
        if (foundPath != nullptr) {
            path = *foundPath;
            status = Status::FoundPath;
        }

        else status = Status::NoPath;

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
void HPAStar::generateClusters() {
    int mapWidth = map->getMapSize().x;
    int mapHeight = map->getMapSize().y;

    // Iterujemy po mapie, przesuwając się co clusterSize pikseli/kafelków
    for (int y = 0; y < mapHeight; y += clusterSize) {
        for (int x = 0; x < mapWidth; x += clusterSize) {
            Cluster cluster;
            cluster.clusterX = x / clusterSize;
            cluster.clusterY = y / clusterSize;

            sf::Color color = sf::Color(rand() % 255, rand() % 255, rand() % 255);

            // Zbieramy wszystkie kafelki należące do danego klastra
            for (int j = y; j < y + clusterSize && j < mapHeight; ++j) {
                for (int i = x; i < x + clusterSize && i < mapWidth; ++i) {
                    int index = map->getIndexFromMapCoords(sf::Vector2i(i, j));

                    MapTile* tile = map->getTile(index);
                    if (tile != nullptr) {
                        cluster.tiles.push_back(tile);
                        //tile->setColor(color);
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
// oraz oblicza, czy kafelek leży na obrzeżu (tj. w pierwszym lub ostatnim wierszu/kolumnie klastra).
// --------------------------------------------------------------------------
bool HPAStar::isBorderTile(MapTile& tile, const Cluster& cluster, int clusterSize) {
    int index = tile.getIndex();
    int tileX = map->getMapCoordsFromIndex(index).x;
    int tileY = map->getMapCoordsFromIndex(index).y;

    // Wyznaczamy lewy-górny róg klastra
    int startX = cluster.clusterX * clusterSize;
    int startY = cluster.clusterY * clusterSize;

    // Kafelek jest na granicy, gdy jego współrzędne odpowiadają krawędziom klastra
    return (tileX == startX ||
            tileY == startY ||
            tileX == startX + clusterSize - 1 ||
            tileY == startY + clusterSize - 1);
}

// --------------------------------------------------------------------------
// Metoda buildAbstractGraph – buduje graf abstrakcyjny łączący klastry.
// Tym razem przy próbie utworzenia połączenia między dwoma klastrami sprawdzamy:
// 1. Czy na odpowiedniej krawędzi danego klastra istnieje kafelek, który jest przechodni.
// 2. Czy w sąsiadującym klastrze na odpowiadającej krawędzi również istnieje przechodni kafelek,
//    przy czym obie pozycje muszą być sąsiadujące (różnica współrzędnych mniejsza lub równa 1).
// Dzięki temu mamy pewność, że między klastrami istnieje rzeczywiste przejście.
// --------------------------------------------------------------------------
void HPAStar::buildAbstractGraph() {
    // Obliczamy liczbę klastrów w poziomie i pionie
    int mapWidth = map->getMapSize().x;
    int mapHeight = map->getMapSize().y;

    int numClustersX = mapWidth / clusterSize + (mapWidth % clusterSize ? 1 : 0);
    int numClustersY = mapHeight / clusterSize + (mapHeight % clusterSize ? 1 : 0);

    // Iterujemy po wszystkich klastrach
    for (Cluster& cluster : clusters) {
        // Wyznaczamy indeks klastra (przyjmujemy, że klastry są ułożone wierszami)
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

// Metoda pomocnicza do tworzenia połączenia między dwoma sąsiadującymi klastrami
bool HPAStar::createClusterConnection(Cluster& cluster, Cluster& neighbor, int clusterIndex, bool isHorizontal) {
    bool connectionFound = false;

    // Określamy, czy połączenie ma być poziome (lewo-prawo) czy pionowe (góra-dół)
    for (MapTile* tile : cluster.borderTiles) {
        int tileIndex = tile->getIndex();
        sf::Vector2i tileCoords = map->getMapCoordsFromIndex(tileIndex);
        bool isTileWalkable = tile->getState() == MapTile::NotCollision;

        if (isHorizontal) {
            // Szukamy kafelka na krawędzi poziomej
            if (isTileWalkable) {
                for (MapTile* neighborTile : neighbor.borderTiles) {
                    int neighborIndex = neighborTile->getIndex();
                    sf::Vector2i neighborCoords = map->getMapCoordsFromIndex(neighborIndex);
                    bool isNeighborWalkable = neighborTile->getState() == MapTile::NotCollision;

                    //TODO: Optimize it! Use only the same index in borderTiles as borderTiles' index
                    bool isNearestConnection = std::abs(tileCoords.y - neighborCoords.y) == 0 && std::abs(tileCoords.x - neighborCoords.x) == 1;
                    if (isNearestConnection && isNeighborWalkable) {
                        ClusterConnection connection = CreateClusterConnection(&cluster, &neighbor, tile, neighborTile);
                        clusterConnections.push_back(connection);
                        connectionFound = true;
                        break;
                    }
                }
            }

        } else {
            // Szukamy kafelka na krawędzi pionowej
            if (tileCoords.y == cluster.clusterY * clusterSize && isTileWalkable) {
                for (MapTile* neighborTile : neighbor.borderTiles) {
                    int neighborIndex = neighborTile->getIndex();
                    sf::Vector2i neighborCoords = map->getMapCoordsFromIndex(neighborIndex);
                    bool isNeighborWalkable = neighborTile->getState() == MapTile::NotCollision;

                    //TODO: Optimize it! Use only the same index in borderTiles as borderTiles' index
                    bool isNearestConnection = std::abs(tileCoords.x - neighborCoords.x) == 0 && std::abs(tileCoords.y - neighborCoords.y) == 1;
                    if (isNearestConnection && isNeighborWalkable) {
                        ClusterConnection connection = CreateClusterConnection(&cluster, &neighbor, tile, neighborTile);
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

ClusterConnection HPAStar::CreateClusterConnection(Cluster* cluster, Cluster* neighbor, MapTile* tile, MapTile* neighborTile) {
    ClusterConnection connection{};
    connection.from = cluster;
    connection.to = neighbor;
    connection.fromTile = tile;
    connection.toTile = neighborTile;

    //sf::Color color = sf::Color(rand() % 255, rand() % 255, rand() % 255);
    //tile->setColor(color);
    //neighborTile->setColor(color);

    return connection;
}

// --------------------------------------------------------------------------
// Metoda getClusterContainingTile – wyszukuje klaster, do którego należy dany kafelek.
// Na podstawie pozycji kafelka oblicza się, w którym klastrze powinien się on znajdować.
// --------------------------------------------------------------------------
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

// --------------------------------------------------------------------------
// Metoda computeAbstractPath – wyznacza abstrakcyjną ścieżkę między klastrem
// startowym a docelowym przy użyciu algorytmu A* działającego na grafie
// utworzonym z klastrów i ich połączeń.
// Tym razem nie ograniczamy się do "start- cel", tylko wykonujemy pełne wyszukiwanie
// w grafie abstrakcyjnym.
// --------------------------------------------------------------------------
std::vector<AbstractNode> HPAStar::computeAbstractPath(Cluster* startCluster, Cluster* targetCluster) {
    // Struktura pomocnicza wykorzystywana przez algorytm A* w abstrakcyjnym grafie
    struct SearchNode {
        Cluster* cluster;          // Wskaźnik do klastra
        MapTile* connectionTile;   // Wybrany kafelek wejścia/dołączenia do klastra
        int gCost;                 // Koszt od startu do tego węzła
        int hCost;                 // Heurystyka (szacowany koszt do celu)
        int totalCost;             // Suma gCost + hCost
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
    startNode->totalCost = startNode->gCost + startNode->hCost;
    startNode->parent = nullptr;
    openList.push_back(startNode);

    SearchNode* targetNode = nullptr;

    // Pętla A*
    while (!openList.empty()) {
        // Wybieramy węzeł z najniższym totalCost
        auto currentIt = openList.begin();
        SearchNode* current = *currentIt;
        for (auto it = openList.begin(); it != openList.end(); ++it) {
            if ((*it)->totalCost < current->totalCost ||
                ((*it)->totalCost == current->totalCost && (*it)->hCost < current->hCost)) {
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

            int tentativeGCost = current->gCost + cost;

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
                neighborNode->totalCost = neighborNode->gCost + neighborNode->hCost;
                neighborNode->parent = current;
                openList.push_back(neighborNode);
            }
            else if (tentativeGCost < neighborNode->gCost) {
                // Jeśli znaleziono lepszą ścieżkę – aktualizujemy węzeł
                neighborNode->gCost = tentativeGCost;
                neighborNode->totalCost = neighborNode->gCost + neighborNode->hCost;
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
        AbstractNode abstractNode{};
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
bool HPAStar::refinePath(const std::vector<AbstractNode>& abstractPath) {
    if (abstractPath.size() < 2) {
        return false; //To nie powinno sie wydarzyc!
    }

    std::vector<MapTile*> refinedPath;
    // Pobieramy instancję mediator’a odpowiedzialnego za wywołanie A*.
    PathfindingMediator* mediator = PathfindingMediator::getInstance();

    // Dla każdego segmentu ścieżki (kolejne pary punktów) wykonujemy:
    for (size_t i = 0; i < abstractPath.size() - 1; ++i) {
        MapTile* segmentStart = abstractPath[i].connectionTile;
        MapTile* segmentTarget = abstractPath[i+1].connectionTile;

        // Generujemy żądanie wyznaczenia ścieżki przy użyciu A*
        std::vector<MapTile*>* segmentPath = FindAStarPathBetweenTiles(segmentStart, segmentTarget);

        // Łączymy kolejne segmenty ścieżki – unikamy duplikacji kafelka łączącego (ostatni kafelek poprzedniego segmentu = pierwszy bieżącego)
        if (!refinedPath.empty() && !segmentPath->empty() && refinedPath.back() == segmentPath->front()) {
            segmentPath->erase(segmentPath->begin());
        }
        refinedPath.insert(refinedPath.end(), segmentPath->begin(), segmentPath->end());
    }

    // Zapisujemy wyznaczoną ścieżkę do zmiennej członkowskiej path
    path = refinedPath;

    for (size_t i = 0; i < path.size() - 1; ++i) {
        path[i]->setColorLua(0, 255, 0);
    }

    return true;
}

std::vector<MapTile*>* HPAStar::FindAStarPathBetweenTiles(MapTile* start,  MapTile* target) {
    PathfindingMediator* mediator = PathfindingMediator::getInstance();
    PathRequest pathRequest = generateAStarPathRequest(start, target);
    std::string guid = mediator->handlePathRequest(pathRequest, *map, true);

    if (mediator->getRequestStatus(guid) == Status::NoPath)
        return nullptr;

    return mediator->getRequestResult(guid);
}

PathRequest HPAStar::generateAStarPathRequest(MapTile* start,  MapTile* target) {
    PathRequest pathRequest;
    pathRequest.startNode = start;
    pathRequest.endNode = target;
    pathRequest.unitCount = 1;
    pathRequest.forceAlgorithm = true;
    pathRequest.algorithm = "A*";

    return pathRequest;
}