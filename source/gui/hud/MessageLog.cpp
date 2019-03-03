#include "MessageLog.h"

MessageLog::MessageLog(void) {

}

void MessageLog::Update(float deltaTime, UIWindow *window) {
    time += deltaTime;

    std::vector<Message>::iterator message = messageQueue.begin();
    if (message != messageQueue.end()) {
        if (time - message->timestamp > messageLifetime) {
            messageQueue.erase(message);
        }
    }

    DrawHud(window);
}

void MessageLog::PushMessage(const char *format, ...) {

    va_list argList;
    va_start(argList, format);

    char message_buffer[1024];
    vsprintf(message_buffer, format, argList);
    va_end(argList);

    Message message = {};
    message.timestamp = time;
    message.message = message_buffer;

    static int messageType = 0;
    message.type = messageType++ % 6;

    if (messageQueue.size() > maxMessagCount) {
        messageQueue.erase(messageQueue.begin());
    }

    messageQueue.push_back(message);
    int a = 0; a = 2;
    if (a)
    {
        message.message = "";
    }
}

void MessageLog::DrawHud(UIWindow *window) {
    if (!window->show) {
        return;
    }

    {
        UITheme theme = UIGetState()->theme;
        UIGetState()->theme.character_size = 13;

        UILabel(window, V2(0.0F, 5.0F), "MESSAGE LOG", UIAlign_Center);

        UIGetState()->theme = theme;
    }

    {
        sf::Color colorTable[6] = {
            sf::Color::White,
            sf::Color::Green,
            sf::Color::Magenta,
            sf::Color::Blue,
            sf::Color::Red,
            sf::Color::Cyan
        };

        UITheme theme = UIGetState()->theme;    

        UILayout layout = UIInitLayout(sf::Vector2f(0.0f, 30.0f), UILayout_Vertical);
        layout.spacing = 10.0f;

        for (size_t messageIndex = 0; messageIndex < messageQueue.size(); messageIndex++) {
            Message *message = messageQueue.begin()._Ptr + messageIndex;

            float text_metrics = UIGetTextMetrics(message->message);
            layout.at.x = window->rect.width / 2.0f - text_metrics / 2.0f; //TODO(): UILabelCentered()

            UIGetState()->theme.colors[UIColor_Text] = colorTable[message->type];
            UILabel(window, &layout, message->message, UIAlign_Center);
        }

        UIGetState()->theme = theme;
    }
}