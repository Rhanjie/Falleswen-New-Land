#include "ExSound.h"
#include "graphics/ResourceManager.h"
#include <sol/sol.hpp>
#include "DeltaTime.h"

void ExSound::init(float delay) {
    this->delay = delay;

    if (this->delay == 0.0f) {
        play();

        finished = true;
    }
}

void ExSound::update() {
    if (finished) {
        return;
    }

    timer += DeltaTime::getDt();

    if (timer >= delay) {
        play();

        timer = 0;
        finished = true;
    }
}

void ExSound::registerForLua() {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

    lua.new_usertype<ExSound>(
            "ExSound", sol::constructors<>(),
            "type", sol::readonly_property(&ExSound::getDelay),
            sol::base_classes, sol::bases<sf::Sound>()
    );
}

float ExSound::getDelay() const {
    return delay;
}

bool ExSound::isFinished() const {
    return finished && getStatus() == sf::Sound::Stopped;
}
