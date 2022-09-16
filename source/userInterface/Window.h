#pragma once
#include "Renderer.h"

namespace Interface {
    namespace WindowStyle {
        enum WindowStyle {
            Modal             = 1 << 1,
            Transparent       = 1 << 2,
            Resizable         = 1 << 3,
            HideTitleBar        = 1 << 4,
            Scrollable         = 1 << 5,
            TitleBarButtons    = 1 << 7,
            HideOnCreation    = 1 << 8,
            DebugFlag       = 1 << 9
        };
    }

    struct View {
        sf::FloatRect Position;
        float Scroll;
        int32_t Clip;
    };

    enum AutoLayoutMode
    {
        AutoLayoutMode_Vertical,
        AutoLayoutMode_Horizontal,
    };

    struct AutoLayoutCursor
    {
        AutoLayoutMode Mode;
        sf::Vector2f Position;
        float LineHeight;

        void Advance(float x, float y);
    };

    class Window {
    public:
        AutoLayoutCursor Cursor;
        float OutlineThickness;
        float TitlebarHeight;

        float ScrollSize;
        float ScrollValue;

        sf::Vector2f ScrollOffset;
        sf::Vector2f ContentSize;
        sf::Vector2f At;

        const char *Name;
        sf::FloatRect ClientArea;
        sf::Keyboard::Key Key;
        
        RenderCommand *FirstCommand;
        RenderCommand *CmdBufferEnd;

        int32_t ID;
        int32_t Hash;
        int32_t Flags;

        int32_t CalledLastFrame;
        int32_t Closed;
        int32_t Minimized;
        uint64_t LastFrameActive;
        int32_t WasSizeSet;

        static constexpr int32_t ViewStackSize = 1;
        int32_t ViewStackIndex;
        View ViewStack[ViewStackSize];

        void SetSize(sf::Vector2f size);
        sf::FloatRect GetTitleBarBounds();
        sf::Vector2f GetPosition();
        void SetPosition(sf::Vector2f position);
        sf::FloatRect GetFullBounds();
        sf::FloatRect ClientToScreen(sf::FloatRect position);
        sf::FloatRect GetResizeHandleBounds();
    };
}