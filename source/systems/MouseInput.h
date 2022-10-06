
#pragma once
#include <SFML/Graphics.hpp>
#include <array>

struct Button
{
	bool state = false;
	bool wasPressed = false;
	bool wasReleased = false;
};

struct MouseInput
{
	sf::Vector2f dragSource;
	sf::Vector2f position;

	bool dragging = false;
	bool dragEnded = false;

	void Update(sf::Vector2f position, const bool allow_inputs);

	//
	int32_t IsDown(sf::Mouse::Button button) const;
	int32_t IsUp(sf::Mouse::Button button) const;

	int32_t wasReleased(sf::Mouse::Button button) const;
	int32_t wasPressed(sf::Mouse::Button button) const;
private:
	bool requestDrag = false;
	bool cancelDrag = false;
	bool updateDrag = false;

	std::array<Button, sf::Mouse::ButtonCount>Buttons;
};