#ifndef FALLESWEN_EXTENSIONS_H
#define FALLESWEN_EXTENSIONS_H

#include <chrono>
#include <vector>

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Color.hpp>
#include <sol/sol.hpp>

std::string getCurrentDate(const std::string &format);
std::vector<std::string> split(char delim, std::string const &text);
int randInt(int min, int max);
int randInt(int max);

sf::Color getColorFromLua(sol::table &data, const std::string &id, sf::Color colorBase = sf::Color::White);

float vectorLength(sf::Vector2f vec);
sf::Vector2f normalize(sf::Vector2f vec);
sf::FloatRect maintainAspectRatio(sf::Vector2f windowSize, sf::Vector2f renderSize);

#endif //FALLESWEN_EXTENSIONS_H
