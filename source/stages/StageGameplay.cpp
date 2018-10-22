#include "StageGameplay.h"

StageGameplay::StageGameplay(sf::RenderWindow *window)
    : Stage(window)
    , player(sf::Color::Red, 100) {
    camera.getView().setSize(window->getSize().x, window->getSize().y);

    hud.init(map, window->getSize());

    sol::state lua;
    lua.open_libraries(sol::lib::base);
    lua.script_file("assets/tiles.lua");

    sol::nested<std::map<std::string, std::vector<std::string>>> raw = lua["tiles"];

    const auto& listmap = raw.source;
    for (const auto& kvp : listmap) {
        std::cout << "Texture ID: " << kvp.first << std::endl;
        std::string path = "<fail path>";

        if (lua["tile"][kvp.first]["texture"] != sol::nil)
            path = lua["tile"][kvp.first]["texture"];

        std::cout << "Texture Path: " << path << std::endl;

        sol::table conf_table = lua["tiles"][kvp.first];

        for (const auto& key_value_pair : conf_table ) {
            sol::object key = key_value_pair.first; //sol::object
            sol::object value = key_value_pair.second;

            std::string test;
            if (key != sol::nil)
                test = key.as<std::string>();

            std::string test2;
            if (value != sol::nil) {
                test2 = value.as<std::string>();

                if (!test2.empty()) {
                    std::cout << "   " << test << " -> " << test2 << std::endl;
                }

                std::cout << "   " << test << " -> <Tablica albo null>" << std::endl;
            }
        }

    }

    Logger::debug("Stage changed to gameplay!");
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
        if ((event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) || event.type == sf::Event::Closed) {
            window->close();
        }

        if (event.type == sf::Event::LostFocus)
            isActive = false;

        if (event.type == sf::Event::GainedFocus)
            isActive = true;

        if (isActive) {
            windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), window->getDefaultView());
            if (hud.getMinimap().getImage().getGlobalBounds().contains(windowMousePosition)) {
                if (event.type == sf::Event::MouseWheelMoved) {
                    if (event.mouseWheel.delta == 1)
                        hud.getMinimap().scale(0.9);
                    if (event.mouseWheel.delta == -1)
                        hud.getMinimap().scale(1.1);
                }
            } else camera.handleEvent(event);

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (hud.interact(map, windowMousePosition) == false)
                    map.interact(hud, player);
            } else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
                map.getInteraction().setChosenObject("");
            }
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    if (isActive) {
        camera.handleInput();

        fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());
        centerTilePosition = Camera::getMapPosition(sf::Vector2f(camera.getView().getCenter()));

        hud.getMinimap().moveMinimap(centerTilePosition.x, centerTilePosition.y);

        hud.update(map, windowMousePosition);
        map.update(fixedMousePosition, camera.getView());
        player.update();
    }


    window->clear(sf::Color(0, 150, 255));

    window->setView(camera.getView());
    map.render(*window);

    window->setView(window->getDefaultView());

    window->draw(hud);
    window->display();
}

