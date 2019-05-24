#ifndef IZOGAME_RESEARCHELEMENT_H
#define IZOGAME_RESEARCHELEMENT_H

#include <SFML/Graphics.hpp>

#include "../Gui.h"
#include "../gui_layout.h"
#include "../../shared.h"
#include "../../utilities/graphics/ResourceManager.h"

class ResearchElement {
public:
    ResearchElement(UIWindow *window, sf::FloatRect rect, sf::Texture* texture);

    void update();
    void activate();

private:
    std::vector<ResearchElement*>parents;
    std::vector<ResearchElement*>childrens;

    UIWindow *window = nullptr;
    sf::Texture* texture = nullptr;
    sf::FloatRect rect;
    bool isActive = false;

    std::string name = "";
    std::string desc = "";

    sf::Vector2f buttonSize = vec2(80.0f, 80.0f);

    void doEffect();
};

#endif //IZOGAME_RESEARCHELEMENT_H
