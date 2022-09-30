#pragma once
#include "../players/Player.h"
#include "../maps/Map.h"
#include "MouseInput.h"
#include <unordered_map>


struct MapBitmap // @NOTE a texture and meta-data required to render a map object on a tile
{
	sf::Vector2i TileSize;
	sf::Vector2f Offset;
	const ExTexture* Texture;
	MapBitmap(void);
	MapBitmap(const char *ID);
	void Draw(sf::RenderTarget& target, const MapTile *const tile, sf::Color color = sf::Color::White) const;
};

class MapCursor
{
public:
	void Execute(sf::RenderTarget& target, Map* _Map, const MouseInput &Input, Player &Player, double time);
};