#pragma once
#include <SFML/Graphics.hpp>

namespace Interface {
    enum class RenderCommandType {
        Null,
        Quad,
        Text,
        ClipRect,
        Max
    };
    
    struct RenCommandQuad {
        RenderCommandType Type;
        size_t Size;
        sf::FloatRect Bounds;
        sf::IntRect TexRect;
        sf::Color FillColor;
        const sf::Texture *Texture;
    };

    struct RenCommandText {
        RenderCommandType Type;
        size_t Size;
        const sf::Font *Font;
        sf::Color FillColor;
        sf::Vector2f Position;
        int32_t CharacterSize;
        char Text[1];
    };

    struct RenCommandClipRect {
        RenderCommandType Type;
        size_t Size;
        sf::FloatRect Bounds;
    };

    union RenderCommand {
        struct {
            RenderCommandType Type;
            size_t Size;
        };

        RenCommandQuad Quad;
        RenCommandText Text;
        RenCommandClipRect ClipRect;
    };

    class CommandBuffer {
        int8_t *Commands;
        int32_t Size;
        int32_t Capacity;
        int32_t CommandCount;

        static constexpr int32_t ClipRectStackSize = 8;
        int32_t ClipRectStackIndex;
        sf::FloatRect ClipRectStack[ClipRectStackSize];

        float Transparency;
    public:       
        void Create(int32_t capacity = 0);
        void Destroy();

        void Flush();

        void *PushCommand(RenderCommandType type, size_t size);

        void AddQuadOutline(sf::FloatRect bounds, sf::Color color, sf::Color outline_color);
        void AddQuad(sf::FloatRect bounds, sf::Color color, const sf::Texture *texture, sf::IntRect tex_rect = sf::IntRect());
        void AddText(const char *text, sf::Vector2f position, sf::Color color, int32_t character_size, const sf::Font *font);
        void AddClipRect(sf::FloatRect bounds);

        void PushClipRect(sf::FloatRect bounds);
        void PopClipRect();

        void SetTransparency(float a);

        static void Draw(sf::RenderTarget &target, RenderCommand *first, RenderCommand *last);
        RenderCommand *End();
        RenderCommand *Front();
    };
}