#ifndef IZOGAME_RESEARCHELEMENT_H
#define IZOGAME_RESEARCHELEMENT_H

#include <SFML/Graphics.hpp>

#include "../Gui.h"
#include "../gui_layout.h"
#include "../../shared.h"
#include "../../utilities/graphics/ResourceManager.h"

class ResearchElement {
public:
    enum Type{SUMMER, WINTER};
    ResearchElement(const std::string& id, sf::FloatRect rect, UIWindow *window, sol::state* lua);

    void addParent(ResearchElement* parent);
    void addChildren(ResearchElement* children);

    void update();
    void activate();

    std::string getId();
    Type getType();

private:
    std::vector<ResearchElement*>parents;
    std::vector<ResearchElement*>childrens;

    UIWindow *window = nullptr;
    sf::Texture* texture = nullptr;
    sf::FloatRect rect;
    bool isActive = false;

    std::string id = "";
    std::string name = "";
    std::string desc = "";
    Type type = SUMMER;

    void doEffect();
};

#endif //IZOGAME_RESEARCHELEMENT_H
