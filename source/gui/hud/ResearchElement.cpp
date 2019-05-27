#include "ResearchElement.h"

/*ResearchElement::ResearchElement(UIWindow *window, sf::FloatRect rect, Type type, sf::Texture *texture) {
    this->window = window;
    this->rect = rect;
    this->type = type;
    this->texture = texture;
}*/

ResearchElement::ResearchElement(const std::string &id, UIWindow *window, sol::state *lua) {
    sol::table data = (*lua)["Research"][id];

    this->window = window;
    this->name = data["name"];
    this->desc = data["desciption"];
    this->type = Type::SUMMER; //data["type"];
    this->rect = Rect(data["rect"][1], data["rect"][2], data["rect"][3], data["rect"][4]);
    this->texture = &ResourceManager::getTexture(data["texture"]);
}

void ResearchElement::update() {
    sf::Vector2f windowSize = vec2(window->rect.width, window->rect.height);

    if(UIButton(window, sf::FloatRect(rect.left, rect.top, rect.width, rect.height), "", texture, nullptr)) {
        this->activate();
    }
}

void ResearchElement::activate() {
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
