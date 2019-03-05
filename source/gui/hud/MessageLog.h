#pragma once
#include "../../shared.h"
#include "../Gui.h"

class MessageLog {
public:
    MessageLog(void);

    void Update(float deltaTime, UIWindow *window);  
    void PushMessage(const char *format, ...);
private:
    struct Message {
        int type;
        float timestamp;

        std::string message;
    };

    int maxMessagCount = 4;
    float messageLifetime = 20.0f;
    float time = 0.0f;

    float scroll_value = 0.0f;

    std::vector<Message>messageQueue;

    void DrawHud(UIWindow *window);
};