#include "PathfindingMediator.h"
#include "../../maps/Map.h"
#include "dijkstra/DijkstraPathfinding.h"
#include "astar/AStar.h"
#include "hpastar/HPAStar.h"
#include "flowfield/FlowFieldPathfinding.h"

PathfindingMediator* PathfindingMediator::PathfindingMediator::instance = nullptr;

PathfindingMediator* PathfindingMediator::PathfindingMediator::getInstance() {
    if (instance == nullptr)
        instance = new PathfindingMediator();

    return instance;
}

PathfindingMediator::PathfindingMediator() {
    registerAlgorithm("Dijkstra", []() { return std::make_unique<DijkstraPathfinding>(); });
    registerAlgorithm("A*", []() { return std::make_unique<AStar>(); });
    registerAlgorithm("HPA*", []() { return std::make_unique<HPAStar>(); });
    registerAlgorithm("FlowField", []() { return std::make_unique<FlowFieldPathfinding>(); });
}

void PathfindingMediator::registerAlgorithm(const std::string& name, PathfindingFactory pathfindingFactory) {
    algorithmFactories[name] = std::move(pathfindingFactory);
}

IPathfinding* PathfindingMediator::selectBestAlgorithm(const PathRequest& request, Map& map, std::string& outGuid) {
    // TODO: Wymagana implementacja. Przykladowe kryteria wyboru:

    if (request.unitCount > 50) {
        //return selectAlgorithmByName("FlowField", outGuid);
    }

    sf::Vector2i size = map.getMapSize();
    if (size.x * size.y > 1000) {
        //return selectAlgorithmByName("HPAStar", outGuid);
    }

    return selectAlgorithmByName("FlowField", outGuid);

    std::string algorithmNames[] = {"HPA*", "A*", "Dijkstra"};
    int pathfindingIndex = rand() % 3;
    return selectAlgorithmByName(algorithmNames[pathfindingIndex], outGuid);

    //return selectAlgorithmByName("HPA*", outGuid);
    //return selectAlgorithmByName("A*", outGuid);
    //return selectAlgorithmByName("Dijkstra", outGuid);
}

IPathfinding* PathfindingMediator::selectAlgorithmByName(const std::string& name, std::string& outGuid) {
    auto it = algorithmFactories.find(name);
    if (it == algorithmFactories.end())
        return nullptr;

    outGuid = generateGuid();

    std::unique_ptr<IPathfinding> newAlgorithm = it->second();
    activeAlgorithmInstances[outGuid] = std::move(newAlgorithm);

    return activeAlgorithmInstances[outGuid].get();
}

std::string PathfindingMediator::handlePathRequest(const PathRequest& request, Map& map, bool forceMainThread) {
    IPathfinding* algorithm = nullptr;

    std::string requestGUID;

    if (request.forceAlgorithm && !request.algorithm.empty())
        algorithm = selectAlgorithmByName(request.algorithm, requestGUID);

    else algorithm = selectBestAlgorithm(request, map, requestGUID);

    algorithm->initialize(requestGUID, map, *request.startNode, *request.endNode);

    if (!forceMainThread) {
        std::thread findPathThread(&IPathfinding::execute, algorithm);
        findPathThread.detach();
    }

    else algorithm->execute();

    return requestGUID;
}

IPathfinding* PathfindingMediator::getRequest(const std::string& guid) {
    return activeAlgorithmInstances[guid].get();
}

IPathfinding::Status PathfindingMediator::getRequestStatus(const std::string& guid) {
    auto algorithmInstance = getRequest(guid);
    if (algorithmInstance == nullptr)
        return IPathfinding::NoPath;

    return getRequest(guid)->getStatus();
}

std::vector<MapTile*>* PathfindingMediator::getRequestResult(const std::string& guid) {
    return getRequestResultFromAnotherSource(guid, nullptr);
}

std::vector<MapTile*>* PathfindingMediator::getRequestResultFromAnotherSource(const std::string& guid, MapTile* sourcePoint) {
    auto algorithmInstance = getRequest(guid);
    if (algorithmInstance == nullptr || algorithmInstance->getStatus() != IPathfinding::FoundPath)
        return {};

    if (sourcePoint == nullptr)
        sourcePoint = algorithmInstance->getStart();

    return &algorithmInstance->getFoundPath(sourcePoint);
}

void PathfindingMediator::disposeRequest(const std::string& guid) {
    auto algorithmInstance = getRequest(guid);
    if (algorithmInstance == nullptr)
        return;

    activeAlgorithmInstances.erase(guid);
}