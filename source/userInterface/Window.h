#pragma once
#include "Renderer.h"

namespace Interface {
    namespace WindowStyle {
        enum WindowStyle {
            Modal             = 1 << 1,
            Transparent       = 1 << 2,
            Resizable         = 1 << 3,
            NoTitlebar        = 1 << 4,
            Scrollbar         = 1 << 5,
            MinimizeButton    = 1 << 7,
            Popup             = 1 << 8,
            Hidden            = 1 << 9,
        };
    }

    class Window {
    public:
        float OutlineThickness;
        float TitlebarHeight;

        float ScrollSize;
        float ScrollValue;
        float tPopUp;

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

        int32_t CalledLastFrame;
        int32_t Closed;
        int32_t Minimized;
        uint64_t LastFrameActive;
        
        sf::FloatRect GetTitleBarRect();
        sf::Vector2f GetPosition();
        void SetPosition(sf::Vector2f position);
        sf::FloatRect GetFullBounds();
        sf::FloatRect ClientToScreen(sf::FloatRect position);
    };
}