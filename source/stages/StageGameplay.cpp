#include "StageGameplay.h"

#include "../GameManager.h"

StageGameplay::StageGameplay(sf::RenderWindow *window,
	std::string mapSize, std::string terrainType)
    : Stage(window)
    , player(sf::Color::Red, 100)
    , map(&player, &hud) {
    camera.getView().setSize((float)window->getSize().x, (float)window->getSize().y);
	Logger::debug("Stage changed to gameplay!");

    hud.init(map, window->getSize());

	printf("Map configuration: %s, %s\n", mapSize.c_str(), terrainType.c_str());
	map.generate(mapSize, terrainType);
}

void StageGameplay::start(void)
{
	resetGameState();
}

void StageGameplay::exit(void)
{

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
                        hud.getMinimap().scale(0.9f);
                    if (event.mouseWheel.delta == -1)
                        hud.getMinimap().scale(1.1f);
                }
            } else camera.handleEvent(event);

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (hud.interact(map, windowMousePosition) == false)
                    map.interact(player);
            }

            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
                map.getInteraction().setChosenObject("");
            }

			if (event.type == sf::Event::KeyPressed
				&&event.key.code == sf::Keyboard::Enter)
			{
				//gameManager.setStage(new StageMenu(window));
			}
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    if (isActive) {
        camera.handleInput(fixedMousePosition);

        fixedMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());
        centerTilePosition = Camera::getMapPosition(sf::Vector2f(camera.getView().getCenter()));

        hud.getMinimap().moveMinimap(centerTilePosition.x, centerTilePosition.y);

        map.update(fixedMousePosition, camera.getView());
        hud.update(map, windowMousePosition);
        player.update();


        window->clear(sf::Color(0, 150, 255));

        window->setView(camera.getView());
        map.render(*window);

        window->setView(window->getDefaultView());

        window->draw(hud);
        window->display();
    }
}

void StageGameplay::resetGameState(void)
{

}