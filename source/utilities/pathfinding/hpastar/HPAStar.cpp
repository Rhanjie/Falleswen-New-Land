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

//TODO: Implement
// --------------------------------------------------------------------------
// Metoda buildAbstractGraph – buduje graf abstrakcyjny łączący klastry.
// Dla uproszczenia przyjmujemy, że klastry łączą się z sąsiadującymi (lewo, prawo, góra, dół).
// W rzeczywistej implementacji należałoby dodatkowo sprawdzić, czy między klastrami istnieje
// rzeczywiste połączenie (np. brak przeszkód).
// --------------------------------------------------------------------------
void HPAStarPathfinding::buildAbstractGraph() {
    // Obliczamy liczbę klastrów w poziomie – potrzebne do wyliczenia indeksu klastra
    int numClustersX = map->getWidth() / clusterSize + (map->getWidth() % clusterSize ? 1 : 0);
    int numClustersY = map->getHeight() / clusterSize + (map->getHeight() % clusterSize ? 1 : 0);

    // Iterujemy po wszystkich klastrach
    for (Cluster& cluster : clusters) {
        // Obliczamy indeks klastra w wektorze (przyjmujemy, że klastry są ułożone wierszami)
        int clusterIndex = cluster.clusterY * numClustersX + cluster.clusterX;

        // Łączenie z lewym sąsiadem (jeśli istnieje)
        if (cluster.clusterX > 0) {
            int neighborIndex = clusterIndex - 1;
            Cluster& neighbor = clusters[neighborIndex];
            if (!cluster.borderTiles.empty() && !neighbor.borderTiles.empty()) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = cluster.borderTiles.front();  // dla uproszczenia wybieramy pierwszy dostępny kafelek
                connection.toTile = neighbor.borderTiles.front();
                clusterConnections.push_back(connection);
            }
        }
        // Łączenie z prawym sąsiadem
        if (cluster.clusterX < numClustersX - 1) {
            int neighborIndex = clusterIndex + 1;
            Cluster& neighbor = clusters[neighborIndex];
            if (!cluster.borderTiles.empty() && !neighbor.borderTiles.empty()) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = cluster.borderTiles.front();
                connection.toTile = neighbor.borderTiles.front();
                clusterConnections.push_back(connection);
            }
        }
        // Łączenie z górnym sąsiadem
        if (cluster.clusterY > 0) {
            int neighborIndex = clusterIndex - numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            if (!cluster.borderTiles.empty() && !neighbor.borderTiles.empty()) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = cluster.borderTiles.front();
                connection.toTile = neighbor.borderTiles.front();
                clusterConnections.push_back(connection);
            }
        }
        // Łączenie z dolnym sąsiadem
        if (cluster.clusterY < numClustersY - 1) {
            int neighborIndex = clusterIndex + numClustersX;
            Cluster& neighbor = clusters[neighborIndex];
            if (!cluster.borderTiles.empty() && !neighbor.borderTiles.empty()) {
                ClusterConnection connection;
                connection.from = &cluster;
                connection.to = &neighbor;
                connection.fromTile = cluster.borderTiles.front();
                connection.toTile = neighbor.borderTiles.front();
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
// Metoda computeAbstractPath – oblicza abstrakcyjną ścieżkę między klastrem startowym
// a docelowym. W tej uproszczonej wersji, jeśli punkty należą do tego samego klastra,
// zwracamy jeden węzeł; w przeciwnym przypadku tworzymy ścieżkę z dwóch węzłów.
// W rzeczywistej implementacji należałoby wykonać A* na grafie klastrów.
// --------------------------------------------------------------------------
std::vector<HPAStarPathfinding::AbstractNode> HPAStarPathfinding::computeAbstractPath(Cluster* startCluster, Cluster* targetCluster) {
    std::vector<AbstractNode> abstractPath;
    if (startCluster == targetCluster) {
        AbstractNode node;
        node.cluster = startCluster;
        node.connectionTile = start; // punkt startowy
        abstractPath.push_back(node);
    } else {
        // Uproszczona wersja: ścieżka składa się tylko z węzła startowego i docelowego
        AbstractNode nodeStart;
        nodeStart.cluster = startCluster;
        nodeStart.connectionTile = start;
        abstractPath.push_back(nodeStart);

        AbstractNode nodeTarget;
        nodeTarget.cluster = targetCluster;
        nodeTarget.connectionTile = target;
        abstractPath.push_back(nodeTarget);
    }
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