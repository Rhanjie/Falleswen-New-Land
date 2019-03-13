#include "MapChunk.h"

void MapChunk::create(const ExTexture &texture, size_t size, sf::Vector2i tileS) {
    tileset = texture;
    vertices.clear();
    vertices.setPrimitiveType(sf::Quads);
    vertices.resize(size * 4);
    tileSize = tileS;
    tiles.resize(size / 4);
}

void MapChunk::addTile(MapTile* tile, int index, MapChunkType type, sf::Vector2f position, sf::Color color) {
    int texturePos = 0;
    if (type == MapChunkType::TERRAIN) {
        texturePos = tileSize.x * randInt(0, 2);
    } else {
        texturePos = tileSize.x * 3;
        position.y += 3;
    }

    tiles[index].tile = tile;
    tiles[index].originalColor = tiles[index].currrentColor = color;

    sf::Vertex* quad = &vertices[index * 4];

    quad[0].position = position;
    quad[1].position = sf::Vector2f(position.x + tileSize.x, position.y);
    quad[2].position = sf::Vector2f(position.x + tileSize.x, position.y + tileSize.y);
    quad[3].position = sf::Vector2f(position.x, position.y + tileSize.y);

    quad[0].texCoords = sf::Vector2f(texturePos, 0);
    quad[1].texCoords = sf::Vector2f(texturePos + tileSize.x, 0);
    quad[2].texCoords = sf::Vector2f(texturePos + tileSize.x, tileSize.y);
    quad[3].texCoords = sf::Vector2f(texturePos, tileSize.y);

    quad[0].color = color;
    quad[1].color = color;
    quad[2].color = color;
    quad[3].color = color;
}

void MapChunk::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    states.texture = &tileset;
    target.draw(vertices, states);
}

//TODO: Problem with this method
int MapChunk::getIndexByTile(MapTile* tile) {
    for (unsigned int i = 0; i < tiles.size(); i++) {
        if (tiles[i].tile == tile) return i;
    }
    return -1;
}

void MapChunk::setColor(MapTile* tile, sf::Color color) {
    int index = this->getIndexByTile(tile);
    if (index != -1) {
        sf::Vertex* quad = &vertices[index * 4];
        quad[0].color = color;
        quad[1].color = color;
        quad[2].color = color;
        quad[3].color = color;
    }
}

void MapChunk::setOriginalColor(MapTile* tile) {
    int index = this->getIndexByTile(tile);
    if (index != -1) {
        sf::Color color = tiles[index].originalColor;
        sf::Vertex* quad = &vertices[index * 4];
        quad[0].color = color;
        quad[1].color = color;
        quad[2].color = color;
        quad[3].color = color;
    }
}