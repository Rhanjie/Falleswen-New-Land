#pragma once
#include "Renderer.h"

namespace Interface
{
    namespace WindowStyle
    {
        enum WindowStyle
        {
            Modal             = 1 << 1,
            Transparent       = 1 << 2,
            Resizable         = 1 << 3,
            NoTitlebar        = 1 << 4,
            Scrollbar         = 1 << 5,
        };
    }

    class Window
    {
    public:
        float OutlineThickness;
        float TitlebarHeight;

        float ScrollSize;
        float ScrollValue;

        sf::Vector2f ScrollOffset;
        sf::Vector2f ContentSize;
        sf::Vector2f At;

        const char *Name;
        sf::FloatRect ClientArea;
        
        RenderCommand *FirstCommand;
        RenderCommand *CmdBufferEnd;

        int32_t ID;
        int32_t Hash;

        int32_t CalledLastFrame;
        int32_t Closed;
        uint64_t LastFrameActive;
        
        sf::FloatRect GetTitleBarRect(void);
        sf::Vector2f GetPosition(void);
        void SetPosition(sf::Vector2f position);
        sf::FloatRect GetFullBounds(void);
        sf::FloatRect ClientToScreen(sf::FloatRect position);
    };
}