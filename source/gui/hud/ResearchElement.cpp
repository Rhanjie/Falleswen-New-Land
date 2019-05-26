#include "ResearchElement.h"

ResearchElement::ResearchElement(UIWindow *window, sf::FloatRect rect, Type type, sf::Texture *texture) {
    this->window = window;
    this->rect = rect;
    this->type = type;
    this->texture = texture;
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
