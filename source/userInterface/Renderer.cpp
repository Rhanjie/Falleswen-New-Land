#include "Renderer.h"

using namespace Interface;

#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>

#include <SFML/OpenGL.hpp>
#include "../utilities/Logger.h"

#include "Rect.h"

static sf::FloatRect ShrinkRect(sf::FloatRect rect, float amount)
{
    sf::FloatRect result = rect;
    result.left += amount;
    result.top += amount;
    result.width -= amount * 2.0f;
    result.height -= amount * 2.0f;
    return result;
}

void CommandBuffer::Create(int32_t capacity) {
    assert(!Commands);

    Size = 0;
    Capacity = capacity == 0 ? 5 * 1024 * 1024 : capacity;
    Commands = (int8_t *)malloc(Capacity);
    Transparency = 1.0f;

    std::string mbText = std::to_string(Capacity / 1024 / 1024);
    Logger::debug("CommandBuffer::Create() Size=" + mbText + "MB");
}

void CommandBuffer::Flush() {
    Size = 0;
    CommandCount = 0;
    
    assert(ClipRectStackIndex == 0);
}

void CommandBuffer::Destroy() {
    assert(Commands);
    
    free(Commands);
    Commands = 0;
}

inline static void DrawQuad(sf::RenderTarget &target, const RenCommandQuad *command) {
    const sf::FloatRect &bounds = command->Bounds;
    sf::RectangleShape rectangle(sf::Vector2f(bounds.width, bounds.height));
    rectangle.setPosition(bounds.left, bounds.top);
    rectangle.setFillColor(command->FillColor);
    rectangle.setTexture(command->Texture);
    if (command->TexRect.width > 0 && command->TexRect.height > 0)
    {
        rectangle.setTextureRect(command->TexRect);
    }
    target.draw(rectangle);
}

inline static void DrawText(sf::RenderTarget& target, const RenCommandText *command) {
    sf::Text text;
    text.setString(command->Text);
    text.setPosition(floorf(command->Position.x), floorf(command->Position.y));
    text.setFillColor(command->FillColor);
    text.setCharacterSize(command->CharacterSize);

    if (command->Font)
    {
        text.setFont(*command->Font);
    }

    target.draw(text);
}

inline static void DrawClipRect(sf::RenderTarget& target, const RenCommandClipRect* command) {
    sf::FloatRect bounds = command->Bounds;
    glScissor((GLint)bounds.left,
        (GLint)(target.getSize().y - (bounds.height + bounds.top)),
        (GLsizei)bounds.width, (GLsizei)bounds.height);
}

void CommandBuffer::Draw(sf::RenderTarget& target, RenderCommand* first, RenderCommand* last) {
    glEnable(GL_SCISSOR_TEST);

    RenderCommand *command = first;
    while (command != last) {
        switch (command->Type) {
            case RenderCommandType::Quad: {
                DrawQuad(target, (RenCommandQuad *)command);
            } break;

            case RenderCommandType::Text: {
                DrawText(target, (RenCommandText *)command);
            } break;

            case RenderCommandType::ClipRect: {
                DrawClipRect(target, (RenCommandClipRect *)command);
            } break;
        }

        command = (RenderCommand *)((int8_t *)command + command->Size);
    }

    glDisable(GL_SCISSOR_TEST);
}

RenderCommand* CommandBuffer::End() {
    return (RenderCommand *)(Commands + Size);
}

RenderCommand* CommandBuffer::Front() {
    return (RenderCommand *)Commands;
}

#define Push(Type) (RenCommand##Type *)PushCommand(RenderCommandType::Type, sizeof(RenCommand##Type))

void* CommandBuffer::PushCommand(RenderCommandType type, size_t size) {
    assert(Size + size < Capacity);

    RenderCommand *result = (RenderCommand *)(Commands + Size);
    *result = {type, size};

    Size += size;
    CommandCount++;

    return result;
}

void CommandBuffer::AddQuadOutline(sf::FloatRect bounds, sf::Color color, sf::Color outline_color)
{
    AddQuad(bounds, outline_color, 0);
    AddQuad(ShrinkRect(bounds, 1.0f), color, 0);
}

void CommandBuffer::AddQuad(sf::FloatRect bounds, sf::Color color, const sf::Texture* texture, sf::IntRect tex_rect) {
    RenCommandQuad *command = Push(Quad);
    command->Bounds = bounds;
    command->FillColor = sf::Color(color.r, color.g, color.b, (uint8_t)floorf((float)color.a * Transparency));
    command->Texture = texture;
    command->TexRect = tex_rect;
}

void CommandBuffer::AddText(const char* text, sf::Vector2f position, sf::Color color, int32_t character_size, const sf::Font *font) {
    RenCommandText *command = (RenCommandText *)PushCommand(RenderCommandType::Text, sizeof(RenCommandText) + strlen(text));

    command->Font = font;
    command->FillColor = sf::Color(color.r, color.g, color.b, (uint8_t)floorf((float)color.a * Transparency));
    command->Position = position;
    command->CharacterSize = character_size;
    
    strcpy(command->Text, text);
}

void CommandBuffer::AddClipRect(sf::FloatRect bounds) {
    RenCommandClipRect *command = Push(ClipRect);
    command->Bounds = bounds;
}

void CommandBuffer::PushClipRect(sf::FloatRect bounds) {
    if (ClipRectStackIndex > 0) {
        bounds = IntersectRects(ClipRectStack[ClipRectStackIndex - 1], bounds);
    }

    AddClipRect(bounds);

    assert(ClipRectStackIndex < ClipRectStackSize);
    ClipRectStack[ClipRectStackIndex++] = bounds;
}

void CommandBuffer::PopClipRect() {
    assert(ClipRectStackIndex > 0);

    sf::FloatRect bounds;
    if (ClipRectStackIndex <= 1) {
        bounds = sf::FloatRect(0.0f, 0.0f, 5000.0f, 5000.0f);
    }

    else {
        bounds = ClipRectStack[ClipRectStackIndex - 2];
    }

    ClipRectStackIndex--;

    AddClipRect(bounds);
}

void CommandBuffer::SetTransparency(float a)
{
    Transparency = a;
}