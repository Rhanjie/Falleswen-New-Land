#include "Hud.h"

Icon::Icon(const std::string& buildingId, sf::Texture& texture, sf::Vector2f position, sf::Vector2f size)
        : Sprite() {
    this->buildingId = buildingId;

    this->setTexture(texture);
    this->setPosition(position);
    this->setAlpha(150);
}

std::string Icon::getBuildingId() {
    return buildingId;
}

void Icon::setAlpha(int alpha) {
    if(this->getColor().a != alpha) {
        sf::Color color = this->getColor();
        color.a = alpha;

        this->setColor(color);
    }
}

void Hud::init(Map& map, sf::Vector2u windowSize) {
    background.setPosition(0, windowSize.y - 50);
    background.setSize(sf::Vector2f(windowSize.x, 50));

    background.setFillColor(sf::Color(0, 0, 0, 120));

    font.loadFromFile("assets/fonts/Romanica.ttf");
    targetDesc.setFont(font);
    targetDesc.setCharacterSize(15);
    targetDesc.setPosition(400, 30);
    targetDesc.setColor(sf::Color::White);

    texture.loadFromFile("assets/gui/icon1.png");
    std::string idArray[] = {"city_hall", "big_house", "stockpile"};

    for(int i = 0; i < 3; i++)
        panelIcons.push_back(new Icon(idArray[i], texture, sf::Vector2f(5 + (i * 50), windowSize.y - 45), sf::Vector2f(50, 50)));

    minimap.generateImage(map, windowSize);
}

void Hud::changeDescription(const std::string &text) {
    targetDesc.setString(text);
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(background);
    target.draw(targetDesc);

    for(auto icon : panelIcons)
        target.draw(*icon);

    target.draw(minimap.getConstImage());
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    for(auto icon : panelIcons) {
        if (icon->getGlobalBounds().contains(mousePosition)) {
            map.getInteraction().setChosenObject(icon->getBuildingId());

            icon->setAlpha(255);
        }

        else icon->setAlpha(150);
    }
}
