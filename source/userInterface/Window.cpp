#include "Window.h"

using namespace Interface;

sf::Vector2f Window::GetPosition() {
    sf::Vector2f result(ClientArea.left, ClientArea.top - TitlebarHeight);
    return result;
}

void Window::SetSize(sf::Vector2f size)
{
    ClientArea.width = size.x;
    ClientArea.height = size.y;
}

void Window::SetPosition(sf::Vector2f position) {
    ClientArea.left = position.x;
    ClientArea.top = position.y;
}

sf::FloatRect Window::GetFullBounds() {
    sf::FloatRect result = ClientArea;
    result.top -= TitlebarHeight;
    result.height += TitlebarHeight;

    return result;
}

sf::FloatRect Window::ClientToScreen(sf::FloatRect position) {
    sf::FloatRect result = position;
    result.left += ClientArea.left;
    result.top += ClientArea.top;

    return result;
}

sf::FloatRect Window::GetResizeHandleBounds(void)
{
    const sf::Vector2f HandleSize(15.0f, 15.0f);
    sf::FloatRect bb = GetFullBounds();
    sf::FloatRect result = sf::FloatRect((sf::Vector2f(bb.left + bb.width,
        bb.top + bb.height) - HandleSize), HandleSize);
    return result;
}

sf::FloatRect Window::GetTitleBarRect() {
    sf::FloatRect result = ClientArea;
    result.height = TitlebarHeight;
    result.left  -= OutlineThickness;
    result.width += OutlineThickness * 2.0f;

    return result;
}