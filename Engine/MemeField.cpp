#include "MemeField.h"
#include "SpriteCodex.h"
#include <random>

MemeField::MemeField(int nMemes)
	:
	nMemes(nMemes)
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

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			const Vei2 pos = { x, y };
			if (!TileAt(pos).HasMeme())
			{
				TileAt(pos).SetNeighborMemes(CountMemes(pos));
			}
		}
	}
}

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

int MemeField::CountMemes(const Vei2& gridPos) const
{
	int count = 0;
	for (int j = gridPos.y - 1; j <= gridPos.y + 1; j++)
	{
		for (int i = gridPos.x - 1; i <= gridPos.x + 1; i++)
		{
			if (j < 0 || j >= height || i < 0 || i >= width)
			{
				continue;
			}

			const Vei2 pos = { i, j };
			if (TileAt(pos).HasMeme())
			{
				count++;
			}
		}
	}

	return count;
}

bool MemeField::IsMemeRevealed(const Vei2& screenPos) const
{
	const int titleSize = SpriteCodex::tileSize;
	const Vei2 gridPos = { screenPos.x / titleSize, screenPos.y / titleSize };
	const Tile& tile = tiles[gridPos.y * width + gridPos.x];
	return tile.IsRevealed() && tile.HasMeme();
}

MemeField::Tile::Tile(int neighborMemes)
	:
	neighborMemes(neighborMemes)
{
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
	else if (state == State::Hidden)
	{
		SpriteCodex::DrawTileButton(gridPos * SpriteCodex::tileSize, gfx);
	}
	else
	{
		switch (neighborMemes)
		{
		case 0:
			SpriteCodex::DrawTile0(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 1:
			SpriteCodex::DrawTile1(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 2:
			SpriteCodex::DrawTile2(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 3:
			SpriteCodex::DrawTile3(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 4:
			SpriteCodex::DrawTile4(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 5:
			SpriteCodex::DrawTile5(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 6:
			SpriteCodex::DrawTile6(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 7:
			SpriteCodex::DrawTile7(gridPos * SpriteCodex::tileSize, gfx);
			break;
		case 8:
			SpriteCodex::DrawTile8(gridPos * SpriteCodex::tileSize, gfx);
			break;
		}
	}
}

bool MemeField::Tile::HasMeme() const
{
	return hasMeme;
}

bool MemeField::Tile::IsRevealed() const
{
	return state == State::Revealed;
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

void MemeField::Tile::SetNeighborMemes(int neighborMemes)
{
	this->neighborMemes = neighborMemes;
}
