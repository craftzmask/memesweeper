#include "MemeField.h"
#include "SpriteCodex.h"
#include <random>

void MemeField::Draw(Graphics& gfx) const
{
	gfx.DrawRect(GetRect(), SpriteCodex::baseColor);
	for (int y = gridPos.y; y < height; y++)
	{
		for (int x = gridPos.x; x < width; x++)
		{
			const Vei2 gridLoc = { x, y };
			if (TileAt(gridLoc).HasMeme())
			{
				SpriteCodex::DrawTileBomb(gridLoc * SpriteCodex::tileSize, gfx);
			}
			else
			{
				SpriteCodex::DrawTileButton(gridLoc * SpriteCodex::tileSize, gfx);
			}
		}
	}
}

void MemeField::SpawnMemes()
{
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(0, width);
	std::uniform_int_distribution<int> yDist(0, height);

	for (int i = 0; i < nMemes; i++)
	{
		Vei2 pos = { xDist(rng), yDist(rng) };
		while (TileAt(pos).HasMeme())
		{
			pos = { xDist(rng), yDist(rng) };
		}

		TileAt(pos).SetMeme();
	}
}

RectI MemeField::GetRect() const
{
	return RectI(gridPos, width * SpriteCodex::tileSize, height * SpriteCodex::tileSize);
}

const MemeField::Tile& MemeField::TileAt(const Vei2& gridPos) const
{
	return tiles[gridPos.y * width + gridPos.x];
}

MemeField::Tile& MemeField::TileAt(const Vei2& gridPos)
{
	return tiles[gridPos.y * width + gridPos.x];
}

bool MemeField::Tile::HasMeme() const
{
	return hasMeme;
}

void MemeField::Tile::SetMeme()
{
	hasMeme = true;
}
