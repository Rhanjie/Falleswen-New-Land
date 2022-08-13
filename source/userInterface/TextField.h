#pragma once
#include <SFML/Graphics.hpp>

enum TextEditorInputType
{
    InputType_ASCII,
    //InputType_Unicode,
    InputType_Integer,
    InputType_Float,
};

class TextEditorCursor
{
public:
    int32_t At;
    int32_t End;
};

class TextEditor
{
public:
    const sf::Font* Font;
    TextEditorCursor* Cur;

    int32_t FontSize;
    sf::FloatRect Bounds;

    std::string* Buffer;

    TextEditorInputType InputFlags;

    sf::FloatRect ComputeCursorBounds(void);

    sf::Vector2f GetTextPosition(void);
    sf::Vector2f GetPosition(void);

    sf::Vector2f FindScreenPosition(int32_t index);
    void Move(int32_t offset);

    void ValidateCursorPosition(void);
    void Set(int32_t index);
    void Set(sf::Vector2f P);
    int32_t Pick(sf::Vector2f P);

    void Push(uint32_t codepoint);
    void DispatchKeyEvent(sf::Keyboard::Key key);
};

TextEditor CreateTextEditor(TextEditorCursor*cursor, sf::FloatRect bb,std::string *buffer, const sf::Font *font,
    int32_t character_size, TextEditorInputType input_type = InputType_ASCII);