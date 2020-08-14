#pragma once
#include "Renderer.h"
#include "Window.h"
#include "Rect.h"

namespace Interface
{
    typedef int32_t Hash;

    struct SortBufferEntry
    {
        Window *Wnd;
    };

    class UserInterface
    {
        sf::Vector2f CursorPosition;

        static constexpr int32_t MouseButtonCount = 2;
        int32_t MouseButtonPressed[MouseButtonCount];
        int32_t MouseButtonDown[MouseButtonCount];
        sf::Vector2f CursorOffset;
        sf::Vector2f CursorDelta;
        sf::Keyboard::Key PressedKey;

        sf::Vector2f TargetSize;

        Hash Focus;
        CommandBuffer CmdBuffer;
        CommandBuffer FrontBuffer;

        static constexpr int32_t MaxWindowCount = 32;
        int32_t WindowCount;
        Window WindowList[MaxWindowCount];
        SortBufferEntry SortBuffer[MaxWindowCount];
        int32_t NextWindowID;

        Window *Wnd;

        sf::RenderTarget *RenderTarget;
        
        const sf::Font *Font;
        int32_t CharacterSize;

        uint64_t FrameCount;

        static constexpr int32_t HashStackSize = 16;
        int32_t HashStackIndex;
        Hash HashStack[HashStackSize];

        //Window *HoveredWindow;
        int32_t HoveredWindowID;
        int32_t Hovered;
        int32_t LastHash;

        int32_t FindHoveredWindowID(void);
        void EndFrame(void);

        Window *CreateWindow(sf::FloatRect position, const char *name);
        void FocusWindow(Window *window);
        Window *FindWindow(const char *name);
        void ButtonBehaviour(Hash hash, sf::FloatRect bounds, int32_t *hovered, int32_t *pressed, int32_t *released);

        Rect GetItemPosition(Rect r);
        sf::Vector2f GetTextSize(const char *string);
    public:
        UserInterface(sf::RenderTarget &target, const sf::Font &font);
        ~UserInterface(void);

        void DispatchEvent(const sf::Event &event);
        void Begin(void);
        void End(void);
        
        Hash GetHash(const char *key);
        Hash GetHash(const void *data, size_t length);

        int32_t BeginWindow(const char *name, sf::FloatRect rect, int32_t style = 0);
        void EndWindow(void);

        sf::Vector2f GetWindowSize(void);

        void Text(sf::FloatRect position, const char *text);
        void Textf(sf::FloatRect position, const char *format, ...);  
        void Image(sf::FloatRect position, const sf::Texture *texture, sf::Color color = sf::Color::White);
        int32_t Button(sf::FloatRect position, const char *label, const sf::Texture *texture = 0);
        float ScrollbarH(sf::FloatRect position, const char *name, float content_size, float view_size, float value);
        
        void Tooltip(const char *text);

        void PushID(const char *str);
        void PopID(void);

        int32_t ShouldDiscardMouseInput();
        int32_t IsHovered(void);

        void Space(float space);

        void Text(const char *text);
        void Textf(const char *format, ...);

        void Image(const sf::Texture *texture, sf::Color color = sf::Color::White);

        int32_t Button(float width, float height, const char *label, const sf::Texture *texture = 0);
        int32_t Button(const char *label, const sf::Texture *texture = 0);
    };
}
