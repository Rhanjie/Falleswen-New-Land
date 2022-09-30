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

static void DrawTileSelection(sf::RenderTarget& target, sf::Vector2i min,
	sf::Vector2i max, Map* map, double time, const MapBitmap *bitmap = NULL)
{
	const sf::Texture& texture = ResourceManager::getTexture("Tile");
	for (int32_t y = min.y; y <= max.y; y++)
	{
		for (int32_t x = min.x; x <= max.x; x++)
		{
			MapTile* const tile = map->GetTile(sf::Vector2i(x, y));
			if (tile)
			{
				if (tile->IsEmpty())
				{
					const sf::Color A = sf::Color(150, 150, 150, 70);
					const sf::Color B = sf::Color(200, 200, 200, 160);
					RenderSprite(target, texture, tile->getPosition(),
						Blink(A, B, fmodf(time * 1.0f, 1.0f)));
					if (bitmap)
					{
						bitmap->Draw(target, tile, sf::Color(0, 0, 0, 100));
					}
				}
				else
				{
					const sf::Color A = sf::Color(255, 0, 0, 40);
					const sf::Color B = sf::Color(255, 0, 0, 255);
					RenderSprite(target, texture, tile->getPosition(),
						Blink(A, B, fmodf(time * 2.0f, 1.0f)));
				}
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

void MapCursor::Execute(sf::RenderTarget& target, Map *map, const MouseInput& Input, Player& Player, double time)
{
	Debug::BeginPerformanceCounter("Cursor");
	const std::string ID = Player.getInteraction().getChosenID();
	const Mode mode = ID.size() > 0 ? MODE_PLACE : MODE_SELECT;
	switch (mode)
	{
	case MODE_PLACE:
	{
		static constexpr sf::Mouse::Button ActionButton = sf::Mouse::Left;
		const MapBitmap bitmap(ID.c_str());
		switch(bool(Input.Dragging && (bitmap.TileSize.x == 1 && bitmap.TileSize.y == 1)))
		{
		case true:
		{
			const Bounds bb(
				map->GetMapPosition(Input.DragSource),
				map->GetMapPosition(Input.Position));
			DrawTileSelection(target, bb.min, bb.max, map, time, &bitmap);
			if (Input.DragEnded)
			{
				for (int32_t y = bb.min.y; y <= bb.max.y; y++)
				{
					for (int32_t x = bb.min.x; x <= bb.max.x; x++)
					{
						Player.Place(sf::Vector2i(x, y), sf::Vector2i(x, y), ID.c_str()); // -> Place(sf::Vector2i(x,y), ID);
					}
				}
			}
		} break;
		
		case false:
		{
			const sf::Vector2i max = map->GetMapPosition(Input.Position);
			const sf::Vector2i min = max - (bitmap.TileSize - sf::Vector2i(1, 1));
			DrawTileSelection(target, min, max, map, time);
			//
			if (map->CanBePlaced(min, max))
			{
				bitmap.Draw(target, map->GetTile(max), sf::Color(255, 255, 255, 127));
			}
			else
			{
				bitmap.Draw(target, map->GetTile(max), sf::Color(255, 0, 0, 127));
			}
			//
			if (Input.WasPressed(sf::Mouse::Right))
			{
				Player.setObjectToBuild("");
			}
			if (Input.WasReleased(ActionButton))
			{
				Player.Place(min, max, ID.c_str());
			}
		} break;
		}
	} break;
	case MODE_SELECT:
	{
		switch (Input.Dragging)
		{
		case true:
		{
			const sf::FloatRect bounds(Input.DragSource,
				Input.Position - Input.DragSource);
			RenderRectangle(target, bounds, sf::Color(0, 0, 255, 100));
			if (Input.DragEnded)
			{
				Player.chooseWarriorsUnderSelection(bounds);
			}
		} break;
		case false:
		{
			if (Input.WasReleased(sf::Mouse::Left))
			{
				Player.setChosenObject(map->getObject(Input.Position));
			}
		} break;
		}
	} break;
	}
	Debug::EndPerformanceCounter();
}