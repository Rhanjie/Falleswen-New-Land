#ifndef HPASTAR_H
#define HPASTAR_H

#include "../IPathfinding.h"
#include "../PathfindingMediator.h"
#include <climits>
#include <queue>
#include <unordered_set>

class Map;
class MapTile;

// Struktura reprezentująca klaster (obszar) w hierarchii HPA*
struct Cluster {
    int clusterX;                    // indeks klastra w poziomie
    int clusterY;                    // indeks klastra w pionie
    std::vector<MapTile*> tiles;     // wszystkie kafelki należące do tego klastra
    std::vector<MapTile*> borderTiles; // kafelki położone na granicy klastra – potencjalne punkty łączenia z innymi klastrami
};

// Struktura reprezentująca węzeł w abstrakcyjnym grafie, odpowiadający klastrowi
struct AbstractNode {
    Cluster* cluster;       // wskaźnik na klaster
    MapTile* connectionTile; // kafelek, który reprezentuje punkt wejścia/wyjścia z klastra
};

// Struktura reprezentująca połączenie między klastrami w grafie abstrakcyjnym
struct ClusterConnection {
    Cluster* from;
    Cluster* to;
    MapTile* fromTile; // kafelek w klastrze "from", będący punktem przejścia
    MapTile* toTile;   // kafelek w klastrze "to", będący punktem przejścia
};

// Struktura pomocnicza wykorzystywana przez algorytm A* w abstrakcyjnym grafie
struct SearchNode {
    Cluster* cluster;          // Wskaźnik do klastra
    MapTile* connectionTile;   // Wybrany kafelek wejścia/dołączenia do klastra
    int gCost;                 // Koszt od startu do tego węzła
    int hCost;                 // Heurystyka (szacowany koszt do celu)
    int totalCost;             // Suma gCost + hCost
    SearchNode* parent;        // Wskaźnik do rodzica, służący do rekonstrukcji ścieżki
};

class HPAStar : public IPathfinding {
public:
    ~HPAStar() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    std::vector<MapTile*>& getFoundPath(MapTile* startTile) override;
    std::string getAlgorithmName() const override;

private:
    int clusterSize = 10;
    std::vector<Cluster> clusters;
    std::vector<ClusterConnection> clusterConnections;

    void generateClusters();
    void buildAbstractGraph();

    std::vector<AbstractNode> computeAbstractPath(Cluster *startCluster, Cluster *targetCluster);
    bool createClusterConnection(Cluster &cluster, Cluster &neighbor, int clusterIndex, bool isHorizontal);
    bool refinePath(const std::vector<AbstractNode> &abstractPath);

    bool isBorderTile(MapTile &tile, const Cluster &cluster);
    Cluster *getClusterContainingTile(MapTile &tile);

    std::vector<MapTile*>* findAStarPathBetweenTiles(MapTile* start,  MapTile* target);
    PathRequest generateAStarPathRequest(MapTile* start, MapTile* target);

    ClusterConnection createClusterConnection(Cluster* cluster, Cluster* neighbor, MapTile* tile, MapTile* neighborTile);

    int countClusterHeuristic(Cluster *a, Cluster *b);
    int countHeuristic(MapTile* start, MapTile* target);
};

#endif //HPASTAR_H
