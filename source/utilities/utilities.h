#pragma once
#include <inttypes.h>
#include <SFML/Graphics.hpp>
#include <math.h>

static int32_t RoundToI32(float value);
static float Dot(sf::Vector2f A, sf::Vector2f B);
static float Distance(sf::Vector2f A, sf::Vector2f B);
static float Lerp(float A, float B, float t);
static void RenderSprite(sf::RenderTarget& target, const sf::Texture &texture, sf::Vector2f at, sf::Color color);
template <typename T>
static T toRange(T number, T min, T max) {
    if (number > max)
        return max;

    if (number < min)
        return min;

    return number;
}

static int32_t RoundToI32(float value)
{
    int32_t result = (int32_t)floorf(value);
    return result;
}

static float Dot(sf::Vector2f A, sf::Vector2f B)
{
    float result = A.x * B.x + A.y * B.y;
    return result;
}

static float Distance(sf::Vector2f A, sf::Vector2f B)
{
    sf::Vector2f C = B - A;
    float result = sqrtf(Dot(C, C));
    return result;
}

static float Lerp(float A, float B, float t)
{
    float result = (A * (1.0f - t)) + B * t;
    return result;
}

static void RenderSprite(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f at, sf::Color color)
{
    sf::Sprite sprite;
    sprite.setColor(color);
    sprite.setPosition(at);
    sprite.setTexture(texture);
    target.draw(sprite);
}