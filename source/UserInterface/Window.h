#pragma once
#include "Renderer.h"

namespace Interface
{
    class Window
    {
    public:
        float OutlineThickness;
        float TitlebarHeight;

        const char *Name;
        sf::FloatRect ClientArea;
        
        RenderCommand *FirstCommand;
        RenderCommand *CmdBufferEnd;

        int32_t ID;
        uint64_t LastFrameActive;

        sf::FloatRect GetTitleBarRect(void);
        sf::Vector2f GetPosition(void);
        void SetPosition(sf::Vector2f position);
        sf::FloatRect GetFullBounds(void);
        sf::FloatRect ClientToScreen(sf::FloatRect position);
    };
}