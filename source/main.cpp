#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include "Map.h"

#include "utilities/Logger.h"
#include "utilities/ResourceManager.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "izoGame");

    Logger::setDebugMode(true);
    Logger::info("Window was created!");

    sf::View view;
    Map map(&view);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            //TODO: Delete this code when fuctionality will be done
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePosition = sf::Mouse::getPosition(window);

                MapTile* tile = map.getTile(sf::Vector2f(mousePosition.x, mousePosition.y));

                if (tile != nullptr)
                    tile->getSprite().setColor(sf::Color::Red);
            }
        }


        window.clear(sf::Color(0, 150, 255));

        map.render(window);

        window.display();
    }

    return 0;
}
