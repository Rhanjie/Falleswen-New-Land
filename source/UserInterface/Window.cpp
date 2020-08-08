#include "Window.h"

using namespace Interface;

sf::Vector2f Window::GetPosition(void)
{
    sf::Vector2f result(ClientArea.left, ClientArea.top - TitlebarHeight);
    return result;
}

void Window::SetPosition(sf::Vector2f position)
{
    ClientArea.left = position.x;
    ClientArea.top = position.y + TitlebarHeight;
}

sf::FloatRect Window::GetFullBounds(void)
{
    sf::FloatRect result = ClientArea;
    result.top -= TitlebarHeight;
    result.height += TitlebarHeight;

    return result;
}

sf::FloatRect Window::ClientToScreen(sf::FloatRect position)
{
    sf::FloatRect result = position;
    result.left += ClientArea.left;
    result.top += ClientArea.top;

    return result;
}

sf::FloatRect Window::GetTitleBarRect(void)
{
    sf::FloatRect result = ClientArea;
    result.height = TitlebarHeight;
    result.top   -= result.height;
    result.left  -= OutlineThickness;
    result.width += OutlineThickness * 2.0f;

    return result;
}