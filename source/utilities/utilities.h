#pragma once
#include <inttypes.h>
#include <SFML/Graphics.hpp>
#include <math.h>
#include "DeltaTime.h"

#define M_PI 3.14159265358979323846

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

static float lerp(float a, float b, float t) {
    float result = t <= 0.0f ? a :
        t >= 1.0f ? b :
        (a * (1.0f - t) + b * t);

    return result;
}

static sf::Color LerpColor(sf::Color A, sf::Color B, float t)
{
    sf::Color result(
        lerp(A.r, B.r, t),
        lerp(A.g, B.g, t),
        lerp(A.b, B.b, t),
        lerp(A.a, B.a, t));
    return result;
}

static sf::Color Blink(sf::Color A, sf::Color B, float t)
{
    sf::Color result = LerpColor(A, B, fabsf(sinf(t * M_PI)));
    return result;
}

static double GetElapsedTime()
{
    double result = DeltaTime::GetElapsedTime();
    return result;
}

static float GetElapsedTimeF()
{
    float result = (float)GetElapsedTime();
    return result;
}

static void FadeOut(sf::RenderTarget& target, sf::Sprite& sprite, float t)
{
    sf::Color prev_color = sprite.getColor();
    sprite.setColor(LerpColor(prev_color, sf::Color::Black, t));
    target.draw(sprite);
    sprite.setColor(prev_color);
}

//TODO: It's so heavy function. Did you really need it?
static void RenderSprite(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f at, sf::Color color)
{
    sf::Sprite sprite;
    sprite.setColor(color);
    sprite.setPosition(at);
    sprite.setTexture(texture);
    target.draw(sprite);
}