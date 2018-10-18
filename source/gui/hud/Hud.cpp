#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize) {
    this->windowSize = windowSize;

    centerPanel.setTexture(ResourceManager::getTexture("hud_center_panel"));
    leftPanel.setTexture(ResourceManager::getTexture("hud_left_panel"));
    rightPanel.setTexture(ResourceManager::getTexture("hud_right_panel"));

    this->createIconPanel();
    this->createLeftPanel();
    this->createRightPanel();

    resMoney.setTexture(ResourceManager::getTexture("icon_resource_money"));
    resWood.setTexture(ResourceManager::getTexture("icon_resource_wood"));
    resStone.setTexture(ResourceManager::getTexture("icon_resource_stone"));

    resMoney.setPosition(50, windowSize.y-150);
    resWood.setPosition(50, windowSize.y-125);
    resStone.setPosition(50, windowSize.y-100);

    minimap.generateImage(map, windowSize);
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    debugLabel.setString("FPS: " + std::to_string(DeltaTime::getFps())
                      + "\nDT: " + std::to_string(DeltaTime::getDt()));

    if (target != nullptr) {
        targetName.setString(target->getName());
        targetDesc.setString(target->getDesc());
    }

    for(auto icon : iconsPanel) {
        if (icon->getGlobalBounds().contains(mousePosition)) {
            icon->setAlpha(255);
        }
        else {
            icon->setAlpha(150);
        }
    }
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(centerPanel);
    target.draw(leftPanel);
    target.draw(rightPanel);

    for(auto icon : iconsPanel)
        target.draw(*icon);

    target.draw(minimap.getConstImage());

    target.draw(statement);
    target.draw(targetName);
    target.draw(targetDesc);
    target.draw(debugLabel);

    target.draw(resMoney);
    target.draw(resWood);
    target.draw(resStone);
}

void Hud::setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building) {
    target = building;

    targetName.setString(name);
    targetName.setPosition(35 + leftPanel.getTexture()->getSize().x / 2 - targetName.getGlobalBounds().width / 2,
            windowSize.y - leftPanel.getTexture()->getSize().y + 3);

    targetDesc.setString(desc);
    targetDesc.setPosition(45, windowSize.y - leftPanel.getTexture()->getSize().y + 30);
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

    return centerPanel.getGlobalBounds().contains(mousePosition);
}

Minimap &Hud::getMinimap() {
    return minimap;
}

void Hud::createRightPanel() {
    rightPanel.setPosition(windowSize.x - 35 - rightPanel.getTexture()->getSize().x,
                           windowSize.y - 10 - rightPanel.getTexture()->getSize().y);
    //rightPanel.setRotation(45);
}

void Hud::createLeftPanel() {
    leftPanel.setPosition(35, windowSize.y - 10 - leftPanel.getTexture()->getSize().y);

    font.loadFromFile("assets/fonts/Romanica.ttf");
    targetName.setFont(font);
    targetName.setCharacterSize(15);
    targetName.setPosition(0,0);
    targetName.setColor(sf::Color::White);
    targetDesc = targetName;

    debugLabel.setFont(font);
    debugLabel.setCharacterSize(20);
    debugLabel.setPosition(5, 0);
    debugLabel.setColor(sf::Color::Black);
}

void Hud::createIconPanel() {
    statement.setFont(font);
    statement.setColor(sf::Color::Black);
    statement.setCharacterSize(20);
    statement.setString("Choose a good place for your city hall");
    statement.setPosition(windowSize.x / 2 - centerPanel.getTexture()->getSize().x / 2 + 20,
                           windowSize.y - centerPanel.getTexture()->getSize().y - 40);

    centerPanel.setScale((windowSize.x - 130*2)/centerPanel.getTexture()->getSize().x, 1.0);
    centerPanel.setPosition(windowSize.x / 2 - centerPanel.getTexture()->getSize().x / 2,
            windowSize.y - centerPanel.getTexture()->getSize().y - 10);

    float posX = windowSize.x/2-centerPanel.getTexture()->getSize().x/2 + 10;
    iconsPanel.push_back(new Icon("city_hall", ResourceManager::getTexture("icon_1"),
                         sf::Vector2f(posX, windowSize.y - 50), sf::Vector2f(35, 31)));
}

void Hud::unlockBuildings() {
    statement.setString("");

    //TODO: Better icon loader
    std::string idArray[] = {"house", "wood_camp", "delete"};
    float posX = windowSize.x/2-centerPanel.getTexture()->getSize().x/2 + 10;

    iconsPanel.clear();
    for (int i = 0; i < 3; i++) {
        iconsPanel.push_back(
                new Icon(idArray[i], ResourceManager::getTexture("icon_" + std::to_string(i + 2)),
                         sf::Vector2f(posX + (i * 40), windowSize.y - 50), sf::Vector2f(35, 31)));
    }
}

void Hud::setStatement(const std::string &message) {
    statement.setString(message);
}
