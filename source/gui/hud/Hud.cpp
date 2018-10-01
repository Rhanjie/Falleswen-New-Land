#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize) {
    this->windowSize = windowSize;

    this->createLeftPanel();
    this->createIconPanel();

    minimap.generateImage(map, windowSize);
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    debugLabel.setString("FPS: " + std::to_string(DeltaTime::getFps())
                      + "\nDT: " + std::to_string(DeltaTime::getDt()));

    for(auto icon : iconsPanel) {
        if (icon->getGlobalBounds().contains(mousePosition))
            icon->setAlpha(255);

        else icon->setAlpha(200);
    }
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(infoPanel);
    target.draw(background);
    for(auto icon : iconsPanel)
        target.draw(*icon);

    target.draw(minimap.getConstImage());

    target.draw(targetName);
    target.draw(debugLabel);
}

void Hud::setTargetInfo(const std::string &name) {
    targetName.setString(name);
    targetName.setPosition(100 - targetName.getGlobalBounds().width / 2, this->windowSize.y - 180);
}

bool Hud::interact(Map& map, sf::Vector2f mousePosition) {
    for(auto icon : iconsPanel) {
        if (icon->getGlobalBounds().contains(mousePosition)) {
            map.getInteraction().setChosenObject(icon->getBuildingId());

            icon->setAlpha(255);
            return true;
        }

        else icon->setAlpha(150);
    }

    return background.getGlobalBounds().contains(mousePosition);
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::createLeftPanel() {
    background.setPosition(200, windowSize.y - 50);
    background.setSize(sf::Vector2f(windowSize.x - 400, 50));
    background.setFillColor(sf::Color(0, 0, 0, 120));

    //TODO: Better icon loader
    std::string idArray[] = {"city_hall", "house", "wood_camp", "delete"};

    for(int i = 0; i < 4; i++) {
        iconsPanel.push_back(
                new Icon(idArray[i], ResourceManager::getTexture("icon_" + std::to_string(i + 1)),
                         sf::Vector2f(210 + (i * 50), windowSize.y - 45), sf::Vector2f(50, 50)));
    }
}
void Hud::createIconPanel() {
    infoPanel.setPosition(10, windowSize.y - 190);
    infoPanel.setSize(sf::Vector2f(180, 180));
    infoPanel.setFillColor(sf::Color(0, 0, 0, 120));

    font.loadFromFile("assets/fonts/Romanica.ttf");
    targetName.setFont(font);
    targetName.setCharacterSize(15);
    targetName.setPosition(100, windowSize.y - 180);
    targetName.setColor(sf::Color::White);

    debugLabel.setFont(font);
    debugLabel.setCharacterSize(20);
    debugLabel.setPosition(5, 0);
    debugLabel.setColor(sf::Color::Black);
}


