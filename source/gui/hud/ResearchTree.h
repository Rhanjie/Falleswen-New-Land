#ifndef FALLESWEN_RESEARCHTREE_H
#define FALLESWEN_RESEARCHTREE_H

#include <sol/sol.hpp>
#include "ResearchElement.h"
#include "../../players/PlayerData.h"
#include "../../shared.h"
#include <map>

class ResearchTree{
public:
    explicit ResearchTree();

    std::map<std::string, ResearchElement> &getElements();

    void setPointersForLua(PlayerData* data);
    PlayerData* getData();

    void setChosenElement(ResearchElement* chosenElement);
    ResearchElement* getChosenElement();

    void initialize();
private:
    std::map<std::string, ResearchElement>elements;
    ResearchElement* chosenElement = nullptr;

    sf::Vector2f elementSize = vec2(134.0f, 64.0f);

    // -- Pointers for lua --
    PlayerData* data;

    void updateAllPositions(ResearchElement* element);
};

#endif //FALLESWEN_RESEARCHTREE_H
