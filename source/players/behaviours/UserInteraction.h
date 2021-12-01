#ifndef FALLESWEN_USERINTERACTION_H
#define FALLESWEN_USERINTERACTION_H

#include "BasicPlayerInteraction.h"

class Map;
class MapObject;
class Player;
class Hud;
class UserInteraction: public BasicPlayerInteraction {
public:
    explicit UserInteraction(Player* player, Map* map, Hud* hud);

    void selectTileAndObjectUnderMouse(sf::Vector2f position) override;
    void setChosenObject(const std::string& id) override;
    bool interact() override;

    void setSelectionMode(bool isSet);
    bool isSelectionMode() const;
    bool isMouseMoved() const;

    void setStartMousePosition(sf::Vector2f position);
    void setSecondMousePosition(sf::Vector2f position);

    void HandleMouseEvent(const sf::Event& event, const sf::Vector2f &cursor_position);

    sf::FloatRect getRect();
    void updateSelectionRect();
    void renderSelectionRect(sf::RenderTarget& target) const;
    void RenderBrush(sf::RenderTarget& target) const;

    sf::Sprite getChosenSprite() const;

private:
    sf::Sprite chosenSprite = sf::Sprite();

    Player* player;
    Hud* hud;

    sf::RectangleShape selectionShape;

    sf::Vector2f startMousePos;
    sf::Vector2f secondMousePos;

    bool selectionMode = false;
    bool isClicked = false;

    sf::Vector2f CursorPosition;
    sf::Vector2f BrushCenterPosition;
    int32_t Dragging = false;
    BrushType Brush = BrushType_Single;

    void setObjectInfo();
};

#endif //FALLESWEN_USERINTERACTION_H
