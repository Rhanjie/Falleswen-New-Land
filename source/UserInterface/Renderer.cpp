#include "Renderer.h"

using namespace Interface;

#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>

#include <SFML/OpenGL.hpp>

#include "Rect.cpp"

#define PRINT_DEBUG_LOGS
#ifdef PRINT_DEBUG_LOGS
#define LOG(Format, ...) printf(Format, __VA_ARGS__)
#else
#define LOG(FOrmat, ...)
#endif

void CommandBuffer::Create(void)
{
    assert(!Commands);

    CommandCount = 0;
    Capacity = 2;
    Commands = (RenderCommand *)malloc(sizeof(RenderCommand) * Capacity);
}

void CommandBuffer::Flush(void)
{
    CommandCount = 0;

    assert(ClipRectStackIndex == 0);
}

void CommandBuffer::Destroy(void)
{
    assert(Commands);
    
    free(Commands);
    Commands = 0;
}

inline static void DrawQuad(sf::RenderTarget &target, const RenCommandQuad *command)
{
    const sf::FloatRect &bounds = command->Bounds;
    sf::RectangleShape rectangle(sf::Vector2f(bounds.width, bounds.height));
    rectangle.setPosition(bounds.left, bounds.top);
    rectangle.setFillColor(command->FillColor);
    rectangle.setTexture(command->Texture);

    target.draw(rectangle);
}

inline static void DrawText(sf::RenderTarget& target, const RenCommandText *command)
{
    sf::Text text;
    text.setString(command->Text);
    text.setPosition(floorf(command->Position.x), floorf(command->Position.y));
    text.setFillColor(command->FillColor);
    text.setCharacterSize(command->CharacterSize);

    if(command->Font)
    {
        text.setFont(*command->Font);
    }

    target.draw(text);
}

inline static void DrawClipRect(sf::RenderTarget& target, const RenCommandClipRect* command)
{
    sf::FloatRect bounds = command->Bounds;
    glScissor((GLint)bounds.left,
        (GLint)(target.getSize().y - (bounds.height + bounds.top)),
        (GLsizei)bounds.width, (GLsizei)bounds.height);
}

void CommandBuffer::Draw(sf::RenderTarget& target) const
{
    glEnable(GL_SCISSOR_TEST);
    
    for (int32_t index = 0; index < CommandCount; index++)
    {
        RenderCommand *command = Commands + index;
        switch (command->Type)
        {
            case RenderCommandType::Quad:
            {
                DrawQuad(target, (RenCommandQuad *)command);
            } break;

            case RenderCommandType::Text:
            {
                DrawText(target, (RenCommandText *)command);
            } break;

            case RenderCommandType::ClipRect:
            {
                DrawClipRect(target, (RenCommandClipRect *)command);
            } break;
        }
    }

    glDisable(GL_SCISSOR_TEST);
}

#define Push(Type) (RenCommand##Type *)PushCommand(RenderCommandType::Type)

void* CommandBuffer::PushCommand(RenderCommandType type)
{
    //assert(CommandCount < Capacity);
    if (CommandCount >= Capacity)
    {
        Capacity *= 2;
        Commands = (RenderCommand *)realloc(Commands, sizeof(RenderCommand) * Capacity);

        LOG("CommandBuffer realloc, new capacity: %i\n", Capacity);
    }

    RenderCommand *result = Commands + CommandCount++;
    *result = {type};

    return result;
}

void CommandBuffer::AddQuad(sf::FloatRect bounds, sf::Color color, const sf::Texture* texture)
{
    RenCommandQuad *command = Push(Quad);
    command->Bounds = bounds;
    command->FillColor = color;
    command->Texture = texture;
}

void CommandBuffer::AddText(const char* text, sf::Vector2f position, sf::Color color, int32_t character_size, const sf::Font *font)
{
    RenCommandText *command = Push(Text);
    command->Font = font;
    command->FillColor = color;
    command->Position = position;
    command->Text = text;
    command->CharacterSize = character_size;
}

void CommandBuffer::AddClipRect(sf::FloatRect bounds)
{
    RenCommandClipRect *command = Push(ClipRect);
    command->Bounds = bounds;
}

void CommandBuffer::PushClipRect(sf::FloatRect bounds)
{
    if (ClipRectStackIndex > 0)
    {
        bounds = IntersectRects(ClipRectStack[ClipRectStackIndex - 1], bounds);
    }

    AddClipRect(bounds);

    assert(ClipRectStackIndex < ClipRectStackSize);
    ClipRectStack[ClipRectStackIndex++] = bounds;
}

void CommandBuffer::PopClipRect(void)
{
    assert(ClipRectStackIndex > 0);

    sf::FloatRect bounds;
    if (ClipRectStackIndex <= 1)
    {
        bounds = sf::FloatRect(0.0f, 0.0f, 5000.0f, 5000.0f);
    }
    else
    {
        bounds = ClipRectStack[ClipRectStackIndex - 2];
    }

    ClipRectStackIndex--;

    AddClipRect(bounds);
}