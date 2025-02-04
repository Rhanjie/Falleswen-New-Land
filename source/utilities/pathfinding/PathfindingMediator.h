#ifndef FALLESWEN_PATHFINDINGMEDIATOR_H
#define FALLESWEN_PATHFINDINGMEDIATOR_H

#include <thread>
#include "Node.h"
#include "../../maps/Map.h"
#include "IPathfinding.h"
#include "dijkstra/DijkstraPathfinding.h"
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

    std::string handlePathRequest(const PathRequest& request, Map& map) {
        IPathfinding* algorithm = nullptr;

        std::string requestGUID;

        if (request.forceAlgorithm && !request.algorithm.empty())
            algorithm = selectAlgorithmByName(request.algorithm, requestGUID);

        else algorithm = selectBestAlgorithm(request, map, requestGUID);

        algorithm->initialize(requestGUID, map, *request.startNode, *request.endNode);

        std::thread findPathThread(&IPathfinding::execute, algorithm);
        findPathThread.detach();

        return requestGUID;
    }

    IPathfinding::Status getRequestStatus(const std::string& guid) {
        return activeAlgorithmInstances[guid].get()->getStatus();
    }

    std::vector<MapTile*>* getRequestResult(const std::string& guid) {
        auto algorithmInstance = activeAlgorithmInstances[guid].get();
        if (algorithmInstance->getStatus() != IPathfinding::FoundPath)
            return {};

        return &algorithmInstance->getFoundPath();
    }

    void disposeRequest(const std::string& guid) {
        auto algorithmInstance = activeAlgorithmInstances[guid].get();
        if (algorithmInstance == nullptr)
            return;

        activeAlgorithmInstances.erase(guid);
    }

protected:
    static PathfindingMediator* instance;

    PathfindingMediator()
    {
        registerAlgorithm("Dijkstra", []() { return std::make_unique<DijkstraPathfinding>(); });
        //...
    }

    // Słownik fabryk algorytmów – klucz: nazwa algorytmu
    std::unordered_map<std::string, std::function<std::unique_ptr<IPathfinding>()>> algorithmFactories;
    // Słownik aktywnych instancji algorytmów – klucz: wygenerowany GUID
    std::unordered_map<std::string, std::unique_ptr<IPathfinding>> activeAlgorithmInstances;

    void registerAlgorithm(const std::string& name, PathfindingFactory pathfindingFactory) {
        algorithmFactories[name] = std::move(pathfindingFactory);
    }

    IPathfinding* selectBestAlgorithm(const PathRequest& request, Map& map, std::string& outGuid) {
        // TODO: Wymagana implementacja. Przykladowe kryteria wyboru:

        if (request.unitCount > 50) {
            return selectAlgorithmByName("FlowField", outGuid);
        }

        if (map.getMapSize().x * map.getMapSize().y > 1000) {
            return selectAlgorithmByName("HPAStar", outGuid);
        }

        return selectAlgorithmByName("Dijkstra", outGuid);
    }

    IPathfinding* selectAlgorithmByName(const std::string& name, std::string& outGuid) {
        auto it = algorithmFactories.find(name);
        if (it == algorithmFactories.end())
            return nullptr;

        outGuid = generateGuid();

        std::unique_ptr<IPathfinding> newAlgorithm = it->second();
        activeAlgorithmInstances[outGuid] = std::move(newAlgorithm);

        return activeAlgorithmInstances[outGuid].get();
    }
};

#endif //FALLESWEN_PATHFINDINGMEDIATOR_H