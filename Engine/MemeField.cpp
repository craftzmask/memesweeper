#include "MemeField.h"
#include "SpriteCodex.h"
#include <random>

void MemeField::Draw(Graphics& gfx) const
{
	gfx.DrawRect(GetRect(), SpriteCodex::baseColor);
	for (int y = startGridPos.y; y < height; y++)
	{
		for (int x = startGridPos.x; x < width; x++)
		{
			const Vei2 gridPos = { x, y };
			TileAt(gridPos).Draw(gridPos, gfx);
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
	return RectI(startGridPos, width * SpriteCodex::tileSize, height * SpriteCodex::tileSize);
}

const MemeField::Tile& MemeField::TileAt(const Vei2& gridPos) const
{
	return tiles[gridPos.y * width + gridPos.x];
}

void MemeField::Reveal(const Vei2& screenPos)
{
	const int titleSize = SpriteCodex::tileSize;
	const Vei2 gridPos = { screenPos.x / titleSize, screenPos.y / titleSize };
	TileAt(gridPos).Reveal();
}

void MemeField::Flag(const Vei2& screenPos)
{
	const int titleSize = SpriteCodex::tileSize;
	const Vei2 gridPos = { screenPos.x / titleSize, screenPos.y / titleSize };
	TileAt(gridPos).Flag();
}

MemeField::Tile& MemeField::TileAt(const Vei2& gridPos)
{
	return tiles[gridPos.y * width + gridPos.x];
}

bool MemeField::Contains(const Vei2& point) const
{
	const RectI rect = GetRect();
	return point.x >= rect.left && point.x < rect.right && point.y >= rect.top && point.y < rect.bottom;
}

void MemeField::Tile::Draw(const Vei2& gridPos, Graphics& gfx ) const
{
	if (hasMeme)
	{
		SpriteCodex::DrawTileBomb(gridPos * SpriteCodex::tileSize, gfx);
	}
	else if (state == State::Revealed)
	{
		SpriteCodex::DrawTile0(gridPos * SpriteCodex::tileSize, gfx);
	}
	else if (state == State::Flagged)
	{
		SpriteCodex::DrawTileButton(gridPos * SpriteCodex::tileSize, gfx);
		SpriteCodex::DrawTileFlag(gridPos * SpriteCodex::tileSize, gfx);
	}
	else
	{
		SpriteCodex::DrawTileButton(gridPos * SpriteCodex::tileSize, gfx);
	}
}

bool MemeField::Tile::HasMeme() const
{
	return hasMeme;
}

void MemeField::Tile::SetMeme()
{
	hasMeme = true;
}

void MemeField::Tile::Reveal()
{
	if (state != State::Flagged && state == State::Hidden)
	{
		state = State::Revealed;
	}
}

void MemeField::Tile::Flag()
{
	if (state == State::Hidden)
	{
		state = State::Flagged;
	}
	else if (state == State::Flagged)
	{
		state = State::Hidden;
	}
}
