#ifndef HPASTAR_H
#define HPASTAR_H

#include "../IPathfinding.h"
#include <climits>
#include <queue>

class Map;
class MapTile;

struct Cluster {
    int id;
    int startX, startY; // współrzędne lewego-górnego rogu klastra
    int endX, endY;     // współrzędne prawego-dolnego rogu klastra
    std::vector<MapTile*> entrances;
};

struct AbstractNode {
    MapTile* tile;                         // Kafelek reprezentujący wejście
    std::unordered_set<int> clusterIds;    // Zbiór identyfikatorów klastrów, do których należy to wejście
    std::vector<std::pair<AbstractNode*, float>> neighbors; // Sąsiedzi w grafie – para: wskaźnik i koszt przejścia
};

class HPAStar : public IPathfinding {
public:
    ~HPAStar() override;

    void initialize(const std::string &id, Map& map, MapTile& newStart, MapTile& newTarget) override;
    void execute() override;

    std::vector<MapTile*>& getFoundPath() override;
    std::string getAlgorithmName() const override;

private:
    int clusterSize = 10;
    std::vector<Cluster> clusters;
    std::vector<AbstractNode*> abstractNodes;

    void buildClusters(int clusterSize);
    void computeClusterEntrances();
    void buildAbstractGraph();

    std::vector<AbstractNode*> abstractAStar(
        const std::vector<AbstractNode*>& startNodes,
        const std::vector<float>& startCosts,
        const std::vector<AbstractNode*>& goalNodes);
};



#endif //HPASTAR_H
