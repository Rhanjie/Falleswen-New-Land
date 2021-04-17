#pragma once

#include <inttypes.h>
#include <map>
#include <string>

struct GameplayEvents
{
    std::map<std::string, int32_t>GatheredResources;
    std::string PlacedBuilding;

    int32_t ResearchButtonPressed;
    std::string ResearchedElement;

    int32_t DialogClosed;
    void Clear();
};
