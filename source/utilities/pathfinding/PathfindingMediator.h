#ifndef FALLESWEN_PATHFINDINGMEDIATOR_H
#define FALLESWEN_PATHFINDINGMEDIATOR_H

#include <thread>
#include <functional>
#include "Node.h"
#include "IPathfinding.h"
#include "dijkstra/DijkstraPathfinding.h"
#include "astar/AStar.h"
#include "../../utilities/utilities.h"

struct PathRequest {
    MapTile* startNode;
    MapTile* endNode;
    int unitCount;
    bool forceAlgorithm;
    std::string algorithm;
};

using PathfindingFactory = std::function<std::unique_ptr<IPathfinding>()>;

class PathfindingMediator {
public:
    static PathfindingMediator* getInstance();

    PathfindingMediator(PathfindingMediator& other) = delete;
    void operator=(const PathfindingMediator&) = delete;

    std::string handlePathRequest(const PathRequest& request, Map& map, bool forceMainThread);
    IPathfinding* getRequest(const std::string& guid);
    IPathfinding::Status getRequestStatus(const std::string& guid);
    std::vector<MapTile*>* getRequestResult(const std::string& guid);
    std::vector<MapTile*>* getRequestResultFromAnotherSource(const std::string& guid, MapTile* sourcePoint);

    void disposeRequest(const std::string& guid);

protected:
    static PathfindingMediator* instance;

    // Słownik fabryk algorytmów – klucz: nazwa algorytmu
    std::unordered_map<std::string, std::function<std::unique_ptr<IPathfinding>()>> algorithmFactories;
    // Słownik aktywnych instancji algorytmów – klucz: wygenerowany GUID
    std::unordered_map<std::string, std::unique_ptr<IPathfinding>> activeAlgorithmInstances;

    PathfindingMediator();

    void registerAlgorithm(const std::string& name, PathfindingFactory pathfindingFactory);
    IPathfinding* selectBestAlgorithm(const PathRequest& request, Map& map, std::string& outGuid);
    IPathfinding* selectAlgorithmByName(const std::string& name, std::string& outGuid);
};

#endif //FALLESWEN_PATHFINDINGMEDIATOR_H