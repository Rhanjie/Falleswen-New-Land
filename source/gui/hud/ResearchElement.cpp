#include "ResearchElement.h"

ResearchElement::ResearchElement(const std::string &id, UIWindow *window, sol::state *lua) {
    sol::table data = (*lua)["Research"][id];

    this->window = window;
    this->name = data["name"];
    this->desc = data["desciption"];
    this->type = Type::SUMMER; //data["type"];
    this->rect = Rect(data["rect"][1], data["rect"][2], 80, 80);
    this->texture = &ResourceManager::getTexture(data["texture"]);
}

void ResearchElement::update() {
    sf::Vector2f windowSize = vec2(window->rect.width, window->rect.height);

    if(UIButton(window, rect, "", &ResourceManager::getTexture("research"), nullptr)) {
        this->activate();
    }

    if (isActive) {
        sf::FloatRect rect2 = sf::FloatRect(0, 0, 80, 80);
        UIImage(window, rect, *texture, &rect2);
        //TODO: Change color of UIImage
    }

    UILabel(window, sf::Vector2f(rect.left, rect.top + 80), name);
}

void ResearchElement::activate() {
    //TODO: Activate only if parents are activated

    if (!isActive) {
        isActive = true;

        this->doEffect();
    }
}

void ResearchElement::doEffect() {
    //TODO: Different effects for all research elements
}

ResearchElement::Type ResearchElement::getType() {
    return type;
}
