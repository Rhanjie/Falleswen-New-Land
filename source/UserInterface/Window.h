#pragma once
#include "Renderer.h"

namespace Interface
{
    enum WindowStyle
    {
        Window_Style_Modal             = 1 << 1,
        Window_Style_Transparent       = 1 << 2,
        Window_Style_Resizable         = 1 << 3,
        Window_Style_NoTitlebar        = 1 << 4,
    };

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
        int32_t Hash;

        uint64_t LastFrameActive;
        
        sf::FloatRect GetTitleBarRect(void);
        sf::Vector2f GetPosition(void);
        void SetPosition(sf::Vector2f position);
        sf::FloatRect GetFullBounds(void);
        sf::FloatRect ClientToScreen(sf::FloatRect position);
    };
}