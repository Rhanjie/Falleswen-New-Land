#include "TextField.h"

sf::Vector2f TextEditor::FindScreenPosition(int32_t at)
{
    sf::Vector2f result = GetTextPosition();
    for (int32_t index = 0;
        index < Buffer->size() && index < at;
        index++)
    {
        sf::Glyph glyph = Font->getGlyph(Buffer->at(index), FontSize, false);
        result.x += glyph.advance;
    }
    return result;
}

void TextEditor::Move(int32_t offset)
{
    Set(Cur->At + offset);
}

void TextEditor::Set(int32_t index)
{
    Cur->At = Cur->End = index;
}

sf::Vector2f TextEditor::GetTextPosition(void)
{
    sf::Vector2f result = GetPosition();
    result.x += 4.0f;
    return result;
}

sf::Vector2f TextEditor::GetPosition(void)
{
    sf::Vector2f result = { Bounds.left, Bounds.top };
    return result;
}

sf::FloatRect TextEditor::ComputeCursorBounds(void)
{
    const float height = Bounds.height;

    sf::FloatRect result;
    if (Cur->At == Cur->End)
    {
        sf::Vector2f P = FindScreenPosition(Cur->At);
        result = sf::FloatRect(P.x, P.y, 1.0f, Bounds.height);
    }
    else
    {
        int32_t min = std::min(Cur->At, Cur->End);
        sf::Vector2f A = FindScreenPosition(min);

        int32_t max = std::max(Cur->At, Cur->End);
        sf::Vector2f B = FindScreenPosition(max);

        result = sf::FloatRect(A.x, A.y,
            B.x - A.x, height);
    }
    return result;
}

void TextEditor::DispatchKeyEvent(sf::Keyboard::Key key)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
    {
        switch (key)
        {
        case sf::Keyboard::Right:
        {
            (Cur->End)++;
        } break;
        case sf::Keyboard::Left:
        {
            (Cur->End)--;
        } break;
        }
    }
    else
    {
        switch (key)
        {
        case sf::Keyboard::Right:
        {
            if (Cur->At != Cur->End)
            {
                Set(std::max(Cur->At, Cur->End));
            }
            else
            {
                Move(+1);
            }
        } break;
        case sf::Keyboard::Left:
        {
            Move(-1);
        } break;
        }
    }
}

void TextEditor::Push(uint32_t codepoint)
{
    ValidateCursorPosition();

    if (isalnum(codepoint)) // Backspace
    {
        Buffer->insert(Buffer->begin() + Cur->At, (char)codepoint);
        Move(+1);
    }
    else
    if (codepoint == 8)
    {
        Move(-1);
        Buffer->erase(Buffer->begin() + Cur->At);
    }
}

void TextEditor::ValidateCursorPosition(void)
{
    const int32_t max = (size_t)Buffer->length();
    Cur->At  = std::clamp(Cur->At,  0, max);
    Cur->End = std::clamp(Cur->End, 0, max);
}

TextEditor CreateTextEditor(TextEditorCursor* cursor, sf::FloatRect bb, std::string* buffer, const sf::Font* font,
    int32_t character_size, TextEditorInputType input_type)
{
    TextEditor result = {};
    result.Cur = cursor;
    result.Bounds = bb;
    result.Buffer = buffer;
    result.Font = font;
    result.FontSize = character_size;
    result.InputFlags = input_type;
    return result;
}

int32_t TextEditor::Pick(sf::Vector2f P)
{
    int32_t result = -1;
    
    P.x -= Bounds.left;

    float x = 0.0f;
    auto* at = Buffer->data();
    while (*at)
    {
        auto codepoint = *at++;
        sf::Glyph glyph = Font->getGlyph((sf::Uint32)codepoint,
            FontSize, false);
        if (P.x < x + glyph.bounds.width)
        {
            if (P.x - x > glyph.bounds.width / 2.0f)
            {
                result++;
            }
            break;
        }
        x += glyph.advance;
        result++;
    }
    if (*at == NULL)
    {
        result++;
    }
    return result;
}

void TextEditor::Set(sf::Vector2f P)
{
    int32_t index = Pick(P);
    if (index >= 0)
    {
        Set(index);
    }
}