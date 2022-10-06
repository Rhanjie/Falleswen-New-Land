#include "MouseInput.h"
#include "../utilities/utilities.h"

void MouseInput::Update(sf::Vector2f position, const bool allow_inputs)
{
	this->position = position;

	const bool accept_inputs = allow_inputs && !updateDrag;
	for (int32_t index = 0; index < Buttons.size(); index++)
	{
		Button* button = &Buttons[index];
		const int32_t new_state = sf::Mouse::isButtonPressed((sf::Mouse::Button)index);
		button->wasPressed = (((new_state && !button->state)) && accept_inputs);
		button->wasReleased = (((!new_state && button->state)) && accept_inputs);
		button->state = new_state;
	}

	if (allow_inputs == false)
	{
		requestDrag = false;
		if (IsUp(sf::Mouse::Left) || IsDown(sf::Mouse::Right))
		{
			cancelDrag = true;
		}
	}
	else
	{
		if (dragEnded)
		{
			updateDrag = false;
		}

		dragEnded = false;

		if (wasPressed(sf::Mouse::Left))
		{
			requestDrag = true;
			dragSource = position;
		}
		if (IsDown(sf::Mouse::Left) && requestDrag)
		{
			if (Distance(dragSource, position) >= 15.0f)
			{
				cancelDrag = requestDrag = false;
				updateDrag = true;
			}
		}
		if (IsDown(sf::Mouse::Right))
		{
			cancelDrag = true;
		}
		if (updateDrag && IsUp(sf::Mouse::Left))
		{
			dragEnded = true;
		}
	}

	dragging = (updateDrag && (cancelDrag == false));

}

int32_t MouseInput::IsUp(sf::Mouse::Button button) const
{
	int32_t result = !IsDown(button);
	return result;
}

int32_t MouseInput::IsDown(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].state;
	return result;
}

int32_t MouseInput::wasPressed(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].wasPressed;
	return result;
}

int32_t MouseInput::wasReleased(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].wasReleased;
	return result;
}
