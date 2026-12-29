#ifndef FALLESWEN_USERINTERACTION_H
#define FALLESWEN_USERINTERACTION_H

#include "BasicPlayerInteraction.h"
#include <unordered_map>
#include <cstdint>

struct BrushPosition
{
    sf::Vector2f At;
    sf::Vector2i TileIndex;
    int32_t Valid;
};

class MapTile;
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
    void HandleDrag(const sf::Event& event, const sf::Vector2f& mousePosition);

    sf::FloatRect getRect();
    void updateSelectionRect();
    void renderSelectionRect(sf::RenderTarget& target) const;
    void RenderBrush(sf::RenderTarget& target);

    sf::Sprite getChosenSprite() const;
    sf::Sprite* GetTileSprite(MapTile *tile);

    int32_t CheckForRequiredResources = 0;

    void ExecuteBrushOPs(BrushOperation OP);
private:
    sf::Sprite chosenSprite = sf::Sprite();

    Player* player;
    Hud* hud;

    sf::RectangleShape selectionShape;

    sf::Vector2f startMousePos;
    sf::Vector2f secondMousePos;

    bool selectionMode = false;
    bool isClicked = false;

    int32_t Dragging = false;
    BrushPosition FixedPosition = {};
    BrushPosition CurrentCursorPosition = {};
    BrushType Brush = BrushType_Singular;
    BrushRepeatMode Mode = BrushRepeatMode_Single;

    int32_t IsDragging = 0;
    int32_t DragStart = 0;
    int32_t DragEnd = 0;
    int32_t DragEnded = 0;
    sf::Vector2f DragStartCursorPos;

    sf::RenderTarget* RenderTarget;
    sf::Texture* BrushTexture;

    std::unordered_map<int32_t, sf::Sprite>TileSprites;

    BrushPosition GetBrushPosition(sf::Vector2f at);
    void RenderSpriteOnTile(MapTile* tile, const sf::Texture& texture, sf::Color color);
    void HandleDrag(const sf::Event& event);

    // Brushes

    void Singular(BrushOperation op);
    void Circural(BrushOperation op);
    void Rectangular(BrushOperation op);
    void Linear(BrushOperation op);
    sf::Vector2i Linear(BrushOperation op, int32_t count, int32_t x, int32_t y, sf::Vector2i position);

    void DoBrushOp(BrushOperation op, int32_t x, int32_t y);

    void setObjectInfo();
};

#endif //FALLESWEN_USERINTERACTION_H
