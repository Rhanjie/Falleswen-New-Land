#pragma once
#include <SFML/Graphics.hpp>

namespace Interface
{
    enum class RenderCommandType
    {
        Null,
        Quad,
        Text,
        ClipRect,
        Max
    };
    
    struct RenCommandQuad
    {
        RenderCommandType Type;
        sf::FloatRect Bounds;
        sf::Color FillColor;
        const sf::Texture *Texture;
    };

    struct RenCommandText
    {
        RenderCommandType Type;
        const sf::Font *Font;
        sf::Color FillColor;
        sf::Vector2f Position;
        const char *Text; // TODO(Arc) Text shouldn't be stored as a static string
        int32_t CharacterSize;
    };

    struct RenCommandClipRect
    {
        RenderCommandType Type;
        sf::FloatRect Bounds;
    };

    union RenderCommand
    {
        RenderCommandType Type;
        RenCommandQuad Quad;
        RenCommandText Text;
        RenCommandClipRect ClipRect;
    };

    class CommandBuffer
    {
        RenderCommand *Commands;
        int32_t CommandCount;
        int32_t Capacity;

        static constexpr int32_t ClipRectStackSize = 8;
        int32_t ClipRectStackIndex;
        sf::FloatRect ClipRectStack[ClipRectStackSize];
    public:
        void Create(void);
        void Destroy(void);

        void Flush(void);
        void Draw(sf::RenderTarget &target) const;

        void *PushCommand(RenderCommandType type);

        void AddQuad(sf::FloatRect bounds, sf::Color color, const sf::Texture *texture);
        void AddText(const char *text, sf::Vector2f position, sf::Color color, int32_t character_size, const sf::Font *font);
        void AddClipRect(sf::FloatRect bounds);

        void PushClipRect(sf::FloatRect bounds);
        void PopClipRect(void);
    };
}