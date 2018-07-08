#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include "Map.h"

#include "utilities/Logger.h"
#include "utilities/ResourceManager.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "izoGame");

    Logger::setDebugMode(true);
    Logger::info("Window was created!");

    Map map;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            window.clear(sf::Color(0, 150, 255));

            map.render(window);

            window.display();
        }
    }

    return 0;
}
