#include "Player.h"
#include "../gui/hud/Hud.h"

Player::Player(sf::Color color, int money, Map* mapHandle, Hud* hudHandle, Type type)
    : PlayerData(color, money, mapHandle, hudHandle, type)
    , interaction(this, mapHandle, hudHandle)
    , hudHandle(hudHandle) {

}

void Player::interact() {
    PlayerData::interact();

    interaction.interact();
}

void Player::update() {
    PlayerData::update();

    if (interaction.isSelectionMode()) {
        interaction.updateSelectionRect();
    }
}

void Player::updateMouse(sf::Vector2f mousePosition) {
    interaction.selectTileAndObjectUnderMouse(mousePosition);
}

void Player::reset() {
    PlayerData::reset();
}

void Player::setObjectToBuild(const std::string &name) {
    interaction.setChosenObject(name);
}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    PlayerData::draw(target, states);

    target.draw(interaction.getChosenSprite());

    if (interaction.isSelectionMode()) {
        interaction.renderSelectionRect(target);
    }
}

void Player::addBasicBuildings() {
    hudHandle->resetBuildingsList();

    PlayerData::addBasicBuildings();
}

void Player::addNewBuilding(const std::string& type) {
    PlayerData::addNewBuilding(type);

    if (buildingsData.find(type) == buildingsData.end()) {
        buildingsData[type] = ModifiableData();

        std::string iconId = "icon";
        sol::state* lua = ResourceManager::getInstance().getLuaHandle();

        if ((*lua)[type] != sol::nil) {
            sol::table data = (*lua)[type];

            if (data["iconTexture"] != sol::nil)
                iconId = data["iconTexture"];
        }

        hudHandle->pushBuildMenuItem(type, iconId);
    }
}

void Player::chooseWarriorsUnderSelection(sf::FloatRect rect) {
    this->clearChosenWarriors();

    for (auto const& [id, warrior] : warriors) {
        if (rect.intersects(warrior->getSprite().getGlobalBounds())) {
            warrior->setColorLua(255, 0, 0);

            chosenWarriors[id] = warrior;

            //SoundManager::playRelativeSound("warrior_select_1", 0.0f);
        }
    }
}

void Player::clearChosenWarriors() {
    for (auto const& [id, warrior] : warriors) {
        warrior->setColorLua(255, 255, 255);
    }

    chosenWarriors.clear();
}

bool Player::Place(sf::Vector2i min, sf::Vector2i max, const char* ID)
{
    bool result = false;
    if (hasSufficientResources(ID))
    {
        if (mapHandle->CanBePlaced(min, max))
        {
            if (mapHandle->setObjectOnTiledPosition(ID, *this, max))
            {
                result = true;
                if (strcmp(ID, "cityHall") == 0)
                {
                    addBasicBuildings();
                    interaction.setChosenObject("");
                }
            }
            else
            {

            }
        }
        else
        {
            
        }
    }
    else
    {
        Say("Couldn't place : Insufficient resources!");
    }
    return result;
}

void Player::Say(const char* Message, ...)
{
    std::string formatted_message;
    formatted_message.resize(64);
    
    va_list Arguments;
    va_start(Arguments, Message);
    std::vsnprintf(&formatted_message[0], formatted_message.size(), Message, Arguments);
    va_end(Arguments);
    
    const std::string full_message = "Player 1 : " + formatted_message;
    hudHandle->PushMessage(full_message.c_str());
}

void Player::registerForLua() {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    lua.new_usertype<Player>(
            "Player", sol::constructors<Player(sf::Color, int, Map*, Hud*, Type type)>()
            //"money", sol::readonly_property(&PlayerData::getMoney),

            //TODO: Register all properties and methods
    );
}

UserInteraction &Player::getInteraction() {
    return interaction;
}
