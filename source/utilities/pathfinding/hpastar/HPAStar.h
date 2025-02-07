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
    // Można dodać: std::vector<MapTile*> entrances;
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



    void buildClusters(int clusterSize);
    void computeClusterEntrances();
    void buildAbstractGraph();


};



#endif //HPASTAR_H
