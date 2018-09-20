#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize) {
    background.setPosition(0, windowSize.y - 50);
    background.setSize(sf::Vector2f(windowSize.x, 50));
    background.setFillColor(sf::Color(0, 0, 0, 120));

    //TODO: Better icon loader
    std::string idArray[] = {"city_hall", "big_house", "stockpile"};

    for(int i = 0; i < 3; i++)
        panelIcons.push_back(new Icon(idArray[i], ResourceManager::getTexture("icon_" + std::to_string(i + 1)), sf::Vector2f(5 + (i * 50), windowSize.y - 45), sf::Vector2f(50, 50)));

    font.loadFromFile("assets/fonts/Romanica.ttf");
    targetDesc.setFont(font);
    targetDesc.setCharacterSize(20);
    targetDesc.setPosition(windowSize.x / 2, windowSize.y - 35);
    targetDesc.setColor(sf::Color::White);

    debugLabel.setFont(font);
    debugLabel.setCharacterSize(20);
    debugLabel.setPosition(5, 0);
    debugLabel.setColor(sf::Color::Black);

    minimap.generateImage(map, windowSize);
}

void Hud::changeDescription(const std::string &text) {
    targetDesc.setString(text);
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(background);
    for(auto icon : panelIcons)
        target.draw(*icon);

    target.draw(minimap.getConstImage());

    target.draw(targetDesc);
    target.draw(debugLabel);
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    debugLabel.setString("FPS: " + std::to_string(DeltaTime::getFps())
                      + "\nDT: " + std::to_string(DeltaTime::getDt()));

    for(auto icon : panelIcons) {
        if (icon->getGlobalBounds().contains(mousePosition)) {
            icon->setAlpha(255);
        }

        else icon->setAlpha(150);
    }
}

bool Hud::interact(Map& map, sf::Vector2f mousePosition) {
    for(auto icon : panelIcons) {
        if (icon->getGlobalBounds().contains(mousePosition)) {
            map.getInteraction().setChosenObject(icon->getBuildingId());

            icon->setAlpha(255);
            return true;
        }

        else icon->setAlpha(150);
    }

    return background.getGlobalBounds().contains(mousePosition);
}
