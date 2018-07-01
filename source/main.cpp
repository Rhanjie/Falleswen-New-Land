#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

#include "utilities/Logger.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "izoGame");

    Logger::setDebugMode(true);
    Logger::info("Windows was created!");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            window.clear(sf::Color(0, 150, 255));
            window.display();
        }
    }

    return 0;
}