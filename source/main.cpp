#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include "Map.h"
#include "utilities/Logger.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "izoGame");

    Logger::setDebugMode(true);
    Logger::info("Window was created!");

    sf::View view;
    view.setSize(window.getSize().x, window.getSize().y);

    Map map(&view);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            //TODO: Temporary. Delete this code later
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window), view);

                MapTile* tile = map.getTile(mousePosition);

                if (tile != nullptr)
                    //tile->getSprite().setColor(sf::Color::Red);
                    map.setTile(tile, "");
            }

            //TODO: Temporary. Delete this code when GameManager will be ready
            if (event.type == sf::Event::MouseWheelMoved) {
                if (event.mouseWheel.delta == 1)
                    view.zoom(0.9);
                if (event.mouseWheel.delta == -1)
                    view.zoom(1.1);
            }
        }

        map.update(view);

        window.clear(sf::Color(0, 150, 255));

        window.setView(view);
        map.render(window);

        window.setView(window.getDefaultView());

        window.display();
    }

    return 0;
}