#include "MouseInput.h"
#include "../utilities/utilities.h"

void MouseInput::Update(sf::Vector2f position, const bool allow_inputs)
{
	Position = position;
	for (int32_t index = 0; index < Buttons.size(); index++)
	{
		Button* button = &Buttons[index];
		const int32_t new_state = sf::Mouse::isButtonPressed((sf::Mouse::Button)index);

		button->WasPressed = (((new_state && !button->State)) && allow_inputs);
		button->WasReleased = (((!new_state && button->State)) && allow_inputs);

		if (button->DiscardNextInput && (button->State != new_state))
		{
			button->WasReleased = button->WasPressed = false;
			button->DiscardNextInput = false;
		}

		button->State = new_state;
	}
	//
	if (DragEnded)
	{
		Dragging = false;
	}
	DragEnded = false;
	switch(allow_inputs)
	{
	case true:
	{
		if (WasPressed(sf::Mouse::Left))
		{
			DragSource = Position;
			_RequestDrag = true;
		}
		if (IsDown(sf::Mouse::Left) && _RequestDrag)
		{
			if (Distance(DragSource, Position) >= 15.0f)
			{
				_RequestDrag = false;
				Dragging = true;
			}
		}
		if (Dragging && IsDown(sf::Mouse::Right))
		{
			Dragging = false;

			Buttons[sf::Mouse::Left].DiscardNextInput = true;
			Buttons[sf::Mouse::Right].WasPressed = false;
		}
		if (Dragging && IsUp(sf::Mouse::Left))
		{
			DragEnded = true;
		}
	} break;
	case false:
	{
		_RequestDrag = false;
		if (IsUp(sf::Mouse::Left) || IsDown(sf::Mouse::Right))
		{
			Dragging = false;
		}

		if (IsDown(sf::Mouse::Left)) // @TODO for(Buttons...)
		{
			Buttons[sf::Mouse::Left].DiscardNextInput = true;
		}
	} break;
	}
}

int32_t MouseInput::IsUp(sf::Mouse::Button button) const
{
	int32_t result = !IsDown(button);
	return result;
}

int32_t MouseInput::IsDown(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].State;
	return result;
}

int32_t MouseInput::WasPressed(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].WasPressed;
	return result;
}

int32_t MouseInput::WasReleased(sf::Mouse::Button button) const
{
	int32_t result = Buttons[button].WasReleased;
	return result;
}