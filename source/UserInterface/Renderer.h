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
        size_t Size;
        sf::FloatRect Bounds;
        sf::Color FillColor;
        const sf::Texture *Texture;
    };

    struct RenCommandText
    {
        RenderCommandType Type;
        size_t Size;
        const sf::Font *Font;
        sf::Color FillColor;
        sf::Vector2f Position;
        int32_t CharacterSize;
        char Text[1];
    };

    struct RenCommandClipRect
    {
        RenderCommandType Type;
        size_t Size;
        sf::FloatRect Bounds;
    };

    union RenderCommand
    {
        struct
        {
            RenderCommandType Type;
            size_t Size;
        };

        RenCommandQuad Quad;
        RenCommandText Text;
        RenCommandClipRect ClipRect;
    };

    class CommandBuffer
    {
        int8_t *Commands;
        int32_t Size;
        int32_t Capacity;
        int32_t CommandCount;

        static constexpr int32_t ClipRectStackSize = 8;
        int32_t ClipRectStackIndex;
        sf::FloatRect ClipRectStack[ClipRectStackSize];

    public:       
        void Create(int32_t capacity = 0);
        void Destroy(void);

        void Flush(void);

        void *PushCommand(RenderCommandType type, size_t size);

        void AddQuad(sf::FloatRect bounds, sf::Color color, const sf::Texture *texture);
        void AddText(const char *text, sf::Vector2f position, sf::Color color, int32_t character_size, const sf::Font *font);
        void AddClipRect(sf::FloatRect bounds);

        void PushClipRect(sf::FloatRect bounds);
        void PopClipRect(void);

        static void Draw(sf::RenderTarget &target, RenderCommand *first, RenderCommand *last);
        RenderCommand *End(void);
        RenderCommand *Front(void);
    };
}