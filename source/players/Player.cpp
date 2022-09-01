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
    else
    {
        ((UserInteraction *)&interaction)->RenderBrush(target);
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

std::map<std::string, Human*> &Player::getChosenWarriors() {
    return chosenWarriors;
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

// Sends out a move order to the currently selected units to a specified world location.
// Returns true if the order was processed.
// 
// It's important to note that as of now the target map object is
// pulled out from the global state rather than being found based on the passed cursor position,
// so the function won't behave as expected when called without prior preparation.

bool Player::GiveOrders(sf::Vector2f target_position)
{
    bool result = false;   
    if (!getChosenWarriors().empty())
    {
        {
            // @NOTE send out an attack order if the player
            // clicked on an enemy building

            auto attack_target = dynamic_cast<MapBuilding*>(getChosenObject()); // @TODO find the target object based on the passed cursor position
            if (attack_target)
            {
                if (attack_target->getOwner() != this) { // @NOTE compare ownership so that don't we won't let the player to attack its own building
                    giveAttackOrder(attack_target);
                }
            }
        }
        
        giveGoToOrder(mapHandle->getTile(target_position, Map::CheckType::WHOLE));

        result = true;
    }
    return result;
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
