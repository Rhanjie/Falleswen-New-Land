#pragma once
#include <SFML/System/Vector2.hpp>

struct MapObjectTypeInfo
{
	bool Valid;
	sf::Vector2i TileSize;
	sf::Vector2i TextureOffset;
	ExTexture* Texture;
};