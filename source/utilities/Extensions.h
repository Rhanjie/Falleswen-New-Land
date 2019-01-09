#ifndef IZOGAME_EXTENSIONS_H
#define IZOGAME_EXTENSIONS_H

#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <cmath>

#include <SFML/System/Vector2.hpp>

std::string getCurrentDate(const std::string& format);
std::vector<std::string> split(char delim, std::string const &text);
int randInt(int min, int max);
int randInt(int max);

template<class _T>_T Length(sf::Vector2<_T> vec)
{
	return sqrtf((float)(vec.x * vec.x + vec.y * vec.y));
}

sf::Vector2f Normalize(sf::Vector2f vec);

#endif //IZOGAME_EXTENSIONS_H
