#ifndef IZOGAME_MAPCHUNK_H
#define IZOGAME_MAPCHUNK_H

#include "tiles/MapTile.h"

enum class MapChunkType { TERRAIN, WATER };

struct MapChunkTile {
    MapTile* tile = nullptr;
    sf::Color originalColor;
    sf::Color currrentColor;
};

class MapChunk : public sf::Drawable {
public:
    void create(const ExTexture &texture, size_t size, sf::Vector2i tileS);
    void addTile(MapTile* tile, int index, MapChunkType type, sf::Vector2f position, sf::Color color);
    int getIndexByTile(MapTile* tile);

    void setColor(MapTile* tile, sf::Color color);
    void setOriginalColor(MapTile* tile);

private:
    sf::VertexArray vertices;
    ExTexture tileset;
    sf::Vector2i tileSize;
    std::vector<MapChunkTile> tiles;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};


#endif //IZOGAME_MAPCHUNK_H
