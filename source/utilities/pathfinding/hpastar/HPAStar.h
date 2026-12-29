#ifndef HPASTAR_H
#define HPASTAR_H

#include "../IPathfinding.h"
#include "../PathfindingMediator.h"
#include <climits>
#include <queue>
#include <unordered_set>

class Map;
class MapTile;

struct Cluster {
    int clusterX;
    int clusterY;
    std::vector<MapTile*> tiles;
    std::vector<MapTile*> borderTiles;
};

struct AbstractNode {
    Cluster* cluster;
    MapTile* connectionTile;
};

struct ClusterConnection {
    Cluster* from;
    Cluster* to;
    MapTile* fromTile;
    MapTile* toTile;
};

struct SearchNode {
    Cluster* cluster;
    MapTile* connectionTile;
    int gCost;
    int hCost;
    int totalCost;
    SearchNode* parent;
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
    void refinePath(const std::vector<AbstractNode> &abstractPath);

    bool isBorderTile(MapTile &tile, const Cluster &cluster);
    Cluster *getClusterContainingTile(MapTile &tile);

    std::vector<MapTile*>* findAStarPathBetweenTiles(MapTile* start,  MapTile* target);
    PathRequest generateAStarPathRequest(MapTile* start, MapTile* target);

    ClusterConnection createClusterConnection(Cluster* cluster, Cluster* neighbor, MapTile* tile, MapTile* neighborTile);

    int countClusterHeuristic(Cluster *a, Cluster *b);
    int countHeuristic(MapTile* start, MapTile* target);
};

#endif //HPASTAR_H
