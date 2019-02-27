#include "Hud.h"

void Hud::init(Map& map, sf::Vector2u windowSize) {
    this->windowSize = windowSize;
    target = nullptr;

    centerPanel.setTexture(ResourceManager::getTexture("hudCenterPanel"));
    leftPanel.setTexture(ResourceManager::getTexture("hudLeftPanel"));
    rightPanel.setTexture(ResourceManager::getTexture("hudRightPanel"));

    this->createLeftPanel();
    this->createIconPanel(true);
    this->createRightPanel();

    resMoney.setTexture(ResourceManager::getTexture("iconResourceMoney"));
    resWood. setTexture(ResourceManager::getTexture("iconResourceWood"));
    resStone.setTexture(ResourceManager::getTexture("iconResourceStone"));

    float resPosition = centerPanel.getGlobalBounds().left + centerPanel.getGlobalBounds().width;

    resMoney.setPosition(resPosition - 140, (float)windowSize.y - 43.0f);
    resWood.setPosition (resPosition - 100, (float)windowSize.y - 43.0f);
    resStone.setPosition(resPosition - 60, (float)windowSize.y - 43.0f);

    minimap.generateImage(map, windowSize);
}

void Hud::updateSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;
    target = nullptr;

    //this->createLeftPanel();
    this->createIconPanel(false);
    this->createRightPanel();

    float resPosition = centerPanel.getGlobalBounds().left + centerPanel.getGlobalBounds().width;

    resMoney.setPosition(resPosition - 140, (float)windowSize.y - 43.0f);
    resWood.setPosition (resPosition - 100, (float)windowSize.y - 43.0f);
    resStone.setPosition(resPosition - 60, (float)windowSize.y - 43.0f);

    minimap.setWindowSize(windowSize);
}

void Hud::update(Map &map, sf::Vector2f mousePosition) {
    if (target != nullptr) {
        targetName.setString(target->getName());
        targetDesc.setString(target->getDesc());
    }

    for(auto icon : iconsPanel)
        icon->getGlobalBounds().contains(mousePosition) ? icon->setAlpha(255) : icon->setAlpha(150);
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

    target.draw(resMoney);
    target.draw(resWood);
    target.draw(resStone);
}

void Hud::setTargetInfo(const std::string &name, const std::string &desc, MapBuilding* building) {
    target = building;

    targetName.setString(name);
    targetName.setPosition((float)leftPanel.getTexture()->getSize().x / 2 - targetName.getGlobalBounds().width / 2 + 35,
                           (float)windowSize.y - leftPanel.getTexture()->getSize().y + 6);

    targetDesc.setString(desc);
    targetDesc.setPosition(45, (float)windowSize.y - (float)leftPanel.getTexture()->getSize().y + 30);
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
    rightPanel.setPosition((float)windowSize.x - 35 - (float)rightPanel.getTexture()->getSize().x,
		                   (float)windowSize.y - 10 - (float)rightPanel.getTexture()->getSize().y);
    //rightPanel.setRotation(45);
}

void Hud::createLeftPanel() {
    leftPanel.setPosition(35, (float)windowSize.y - 10 - (float)leftPanel.getTexture()->getSize().y);

    targetName.setString("");
    targetDesc.setString("");

    font.loadFromFile("assets/fonts/Romanica.ttf");
    targetName.setFont(font);
    targetName.setCharacterSize(15);
    targetName.setFillColor(sf::Color::White);
    targetName.setPosition((float)leftPanel.getTexture()->getSize().x / 2 - targetName.getGlobalBounds().width / 2 + 35,
                           (float)windowSize.y - leftPanel.getTexture()->getSize().y + 3);

    targetDesc = targetName;
    targetDesc.setPosition(45, (float)windowSize.y - (float)leftPanel.getTexture()->getSize().y + 30);
}

void Hud::createIconPanel(bool clear) {
    statement.setFont(font);
    statement.setFillColor(sf::Color::Black);
    statement.setCharacterSize(20);
    statement.setString("Choose a good place for your city hall");
    statement.setPosition((float)windowSize.x / 2 - (float)centerPanel.getTexture()->getSize().x / 2 + 20,
                          (float)windowSize.y - (float)centerPanel.getTexture()->getSize().y - 40);


    float difference = (float)windowSize.x - ((float)leftPanel.getTexture()->getSize().x + (float)rightPanel.getTexture()->getSize().x + 100);

    centerPanel.setScale(difference / centerPanel.getLocalBounds().width, 1);
    centerPanel.setPosition((float)leftPanel.getTexture()->getSize().x + 50,
                            (float)windowSize.y - (float)centerPanel.getTexture()->getSize().y - 10);


    if (clear) {
        iconsPanel.clear();

        float posX = centerPanel.getGlobalBounds().left + 10;
        iconsPanel.push_back(new Icon("cityHall", ResourceManager::getTexture("icon1"),
                                      sf::Vector2f(posX, (float) windowSize.y - 50), sf::Vector2f(35, 31)));
    }
}

void Hud::unlockBuildings() {
    statement.setString("");

    //TODO: Better icon loader
    std::string idArray[] = {"house", "woodCamp", "farm", "delete"};

    float posX = centerPanel.getGlobalBounds().left + 10;

    iconsPanel.clear();
    for (int i = 0; i < 4; i++) {
        iconsPanel.push_back(new Icon(idArray[i], ResourceManager::getTexture("icon" + std::to_string(i + 2)),
                                      sf::Vector2f(posX + (i * 40), (float)windowSize.y - 50), sf::Vector2f(35, 31)));
    }
}

void Hud::setStatement(const std::string &message) {
    statement.setString(message);
}