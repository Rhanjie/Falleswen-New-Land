#include "MapCursor.h"
#include "../utilities/utilities.h"
#include "../debugInfrastructure/Debug.h"

static constexpr char* InvalidID = "";

enum Mode
{
	MODE_NONE,

	MODE_SELECT,
	MODE_PLACE,
};

template<typename Type>
static sf::Vector2<Type>Max(sf::Vector2<Type> A, sf::Vector2<Type> B)
{
	sf::Vector2<Type>result(
		std::max(A.x, B.x), std::max(A.y, B.y)
	);
	return result;
}

template<typename Type>
static sf::Vector2<Type>Min(sf::Vector2<Type> A, sf::Vector2<Type> B)
{
	sf::Vector2<Type> result(
		std::min(A.x, B.x), std::min(A.y, B.y)
	);
	return result;
}

static sf::Vector2f GetExTextureBitmapOffset(const ExTexture* texture)
{
	sf::Vector2f result(
		(float)texture->getWFrame() / 2.0f,
		(float)texture->getHFrame());
	return result;
}

static MapBitmap GetMapObjectBitmap(const std::string& ID)
{
	MapBitmap result = MapBitmap();
	if (ID.size())
	{
		sol::table Table = ResourceManager::getTable(ID.c_str());
		if (Table)
		{
			result.Texture = &ResourceManager::getTexture(ID);

			result.TileSize.x = Table.get_or("tileWidth", 1);
			result.TileSize.y = Table.get_or("tileHeight", 1);

			result.Offset = -GetExTextureBitmapOffset(result.Texture);
			result.Offset.x += Table.get_or("positionDiffX", 0);
			result.Offset.y += Table.get_or("positionDiffY", 0);
		}
	}
	return result;
}

static void RenderRectangle(sf::RenderTarget& target, sf::Vector2f min,
	sf::Vector2f max, sf::Color color)
{
	sf::RectangleShape rectangle;
	rectangle.setFillColor(color);
	rectangle.setPosition(min);
	rectangle.setSize(max - min);
	target.draw(rectangle);
}

static void RenderRectangle
(sf::RenderTarget& target, sf::FloatRect bb, sf::Color color)
{
	sf::Vector2f min(bb.left, bb.top);
	sf::Vector2f max = min + sf::Vector2f(bb.width, bb.height);
	RenderRectangle(target, min, max, color);
}

static void RenderTile(sf::RenderTarget& target, MapTile* tile, float time)
{
	if (tile)
	{
		sf::Color A;
		sf::Color B;

		if (tile->IsEmpty())
		{
			A = sf::Color(150, 150, 150, 70);
			B = sf::Color(200, 200, 200, 160);
		}
		else
		{
			A = sf::Color(255, 0, 0, 40);
			B = sf::Color(255, 0, 0, 255);
		}

		RenderSprite(
			target,
			ResourceManager::getTexture("Tile"),
			tile->getPosition(),
			Blink(A, B, fmodf(time * 2.0f, 1.0f)));
	}
}

static void RenderTiles(sf::RenderTarget& target, sf::Vector2i min,
	sf::Vector2i max, Map* map, double time, const MapBitmap *bitmap = NULL)
{
	for (int32_t y = min.y; y <= max.y; y++)
	{
		for (int32_t x = min.x; x <= max.x; x++)
		{
			MapTile* const tile = map->GetTile(sf::Vector2i(x, y));
			RenderTile(target, tile, time);
			if (bitmap && tile->IsEmpty())
			{
				bitmap->Draw(target, tile, sf::Color(0, 0, 0, 100));
			}
		}
	}
}

struct Bounds
{
	sf::Vector2i min;
	sf::Vector2i max;

	Bounds(void);
	Bounds(sf::Vector2i A, sf::Vector2i B);
};

Bounds::Bounds(void)
{

}

Bounds::Bounds(sf::Vector2i A, sf::Vector2i B)
{
	min = Min(A, B);
	max = Max(A, B);
}

MapBitmap::MapBitmap(void)
{
	Texture = NULL;
}

void MapBitmap::Draw(sf::RenderTarget& target, const MapTile* const tile, sf::Color color) const
{
	if (Texture && tile)
	{
		RenderSprite(
			target,
			*Texture,
			(tile->getSurfaceCenter() + Offset),
			color);
	}
}

MapBitmap::MapBitmap(const char* ID)
{
	*this = GetMapObjectBitmap(ID);
}

enum TileSelectionType
{
	TILE_SELECTION_NONE,

	TILE_SELECTION_RECTANGULAR,
	TILE_SELECTION_LINEAR,
};

TileSelectionType GetTileSelectionType(const char* ID)
{
	TileSelectionType result = TILE_SELECTION_NONE;
	sol::table Table = ResourceManager::getTable(ID);
	if (Table)
	{
		std::string type = Table.get_or("brushType", std::string());
		if (type.size())
		{
			if (type == "wall")
			{
				result = TILE_SELECTION_LINEAR;
			}
			else
			if (type == "rectangular")
			{
				result = TILE_SELECTION_RECTANGULAR;
			}
		}
	}
	return result;
}

static void Push(Map *map, std::vector<MapTile*>*tiles, int32_t x, int32_t y)
{
	MapTile* tile = map->GetTile(sf::Vector2i(x, y));
	if (tile)
	{
		tiles->emplace_back(tile);
	}
}

template<typename Type>
sf::Vector2<Type>Abs(sf::Vector2<Type> vector)
{
	sf::Vector2<Type>result(std::abs(vector.x), std::abs(vector.y));
	return result;
}

typedef std::vector<MapTile*>TileSet;

static TileSet select(const sf::Vector2i min, const sf::Vector2i max, Map* map, const TileSelectionType tile_selection_type)
{
	TileSet result;

	switch (tile_selection_type)
	{
	case TILE_SELECTION_RECTANGULAR:
	{
		const Bounds bb(min, max);
		for (int32_t y = bb.min.y; y <= bb.max.y; y++)
		{
			for (int32_t x = bb.min.x; x <= bb.max.x; x++)
			{
				Push(map, &result, x, y);
			}
		}
	} break;
	case TILE_SELECTION_LINEAR:
	{
		const sf::Vector2i count = Abs(max - min);

		int32_t Y = min.y;
		int32_t X = max.x;
		if (count.x < count.y)
		{
			X = min.x;
			Y = max.y;
		}

		for (int32_t x = std::min(min.x, max.x); x <= std::max(min.x, max.x); x++)
		{
			Push(map, &result, x, Y);
		}
		for (int32_t y = std::min(min.y, max.y); y <= std::max(min.y, max.y); y++)
		{
			Push(map, &result, X, y);
		}
	} break;
	}

	return result;
}

void MapCursor::Execute(sf::RenderTarget& target, Map *map, const MouseInput& Input, Player& Player, double time)
{
	Debug::BeginPerformanceCounter("Cursor");
	const std::string ID = Player.getInteraction().getChosenID();
	const Mode mode = ID.size() > 0 ? MODE_PLACE : MODE_SELECT;
	switch (mode)
	{
	case MODE_PLACE:
	{
		const MapBitmap bitmap(ID.c_str());
		const TileSelectionType tile_selection_type = GetTileSelectionType(ID.c_str());
		switch(bool(Input.dragging && (tile_selection_type != TILE_SELECTION_NONE)))
		{
		case true:
		{
			assert(bitmap.TileSize.x == 1 && bitmap.TileSize.y == 1);

			std::vector<MapTile*>tiles = select(
				map->GetMapPosition(Input.dragSource),
				map->GetMapPosition(Input.position),
				map, tile_selection_type);

			for (auto &tile : tiles)
			{
				RenderTile(target, tile, time);
			}

			if (Input.dragEnded)
			{
				for (auto& tile : tiles)
				{
					sf::Vector2i position = map->getMapCoordsFromIndex(tile->getIndex());
					Player.Place(position, position, ID.c_str());
				}
			}
		} break;	
		case false:
		{
			const sf::Vector2i max = map->GetMapPosition(Input.position);
			const sf::Vector2i min = max - (bitmap.TileSize - sf::Vector2i(1, 1));
			RenderTiles(target, min, max, map, time);
			bitmap.Draw(target, map->GetTile(max), sf::Color(255, 255, 255, 127));
			if (Input.wasPressed(sf::Mouse::Right))
			{
				Player.setObjectToBuild("");
			}
			if (Input.wasReleased(sf::Mouse::Left))
			{
				Player.Place(min, max, ID.c_str());
			}
		} break;
		}
	} break;
	case MODE_SELECT:
	{
		switch (Input.dragging)
		{
		case true:
		{
			const sf::FloatRect bounds(Input.dragSource,
				Input.position - Input.dragSource);
			RenderRectangle(target, bounds, sf::Color(0, 0, 255, 100));
			if (Input.dragEnded)
			{
				Player.chooseWarriorsUnderSelection(bounds);
			}
		} break;
		case false:
		{
			if (Input.wasReleased(sf::Mouse::Left))
			{
				Player.setChosenObject(map->getObject(Input.position));
			}
		} break;
		}
	} break;
	}

	Debug::EndPerformanceCounter();
}