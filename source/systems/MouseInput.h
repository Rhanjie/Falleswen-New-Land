#pragma once
#include <SFML/Graphics.hpp>
#include <array>

struct Button
{
	bool State = false;
	bool WasPressed = false;
	bool WasReleased = false;
	bool DiscardNextInput = false;
};

struct MouseInput
{
	sf::Vector2f DragSource;
	sf::Vector2f Position;

	bool Dragging = false;
	bool DragEnded = false;

	void Update(sf::Vector2f position, const bool allow_inputs);

	//
	int32_t IsDown(sf::Mouse::Button button) const;
	int32_t IsUp(sf::Mouse::Button button) const;

	int32_t WasReleased(sf::Mouse::Button button) const;
	int32_t WasPressed(sf::Mouse::Button button) const;
private:
	bool _RequestDrag = false;
	std::array<Button, sf::Mouse::ButtonCount>Buttons;
};