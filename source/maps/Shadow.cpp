#include "Shadow.h"

Shadow::Shadow(const ExTexture& texture, sf::Vector2f position, Map* mapHandle)
    : MapRenderedObject("shadow", texture, position, mapHandle) {
}
