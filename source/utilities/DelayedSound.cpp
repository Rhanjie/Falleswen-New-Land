#include "DelayedSound.h"


void DelayedSound::init(float delay) {
    this->delay = delay;
}

void DelayedSound::registerForLua() {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

    lua.new_usertype<DelayedSound>(
            "DelayedSound", sol::constructors<>(),
            "type", sol::readonly_property(&DelayedSound::getDelay),
            sol::base_classes, sol::bases<sf::Sound>()
    );
}

float DelayedSound::getDelay() const {
    return delay;
}
