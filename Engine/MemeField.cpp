#include "MemeField.h"
#include "SpriteCodex.h"
#include <random>

MemeField::MemeField(const Vei2& center, int nMemes)
	:
	MemeField(center, nMemes, 10, 5)
{
}

MemeField::MemeField(const Vei2& center, int nMemes, int width, int height)
	:
	topLeft(center - Vei2(width * SpriteCodex::tileSize, height * SpriteCodex::tileSize) / 2),
	nMemes(nMemes),
	width(width),
	height(height),
	gameoverSound(L"Engine_spayed.wav")
{
	tiles = new Tile[width * height];

	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(0, width - 1);
	std::uniform_int_distribution<int> yDist(0, height - 1);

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
	gfx.DrawRect(GetRect().GetExpanded(borderWidth), Colors::Blue);
	gfx.DrawRect(GetRect(), SpriteCodex::baseColor);
	
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			const Vei2 screenPos(topLeft + Vei2(x, y) * SpriteCodex::tileSize);
			TileAt(ScreenToGrid(screenPos)).Draw(screenPos, isGameLost, gfx);
		}
	}
}

RectI MemeField::GetRect() const
{
	return RectI(topLeft, width * SpriteCodex::tileSize, height * SpriteCodex::tileSize);
}

const MemeField::Tile& MemeField::TileAt(const Vei2& gridPos) const
{
	return tiles[gridPos.y * width + gridPos.x];
}

void MemeField::Reveal(const Vei2& screenPos)
{
	if (!isGameLost && !IsGameWin())
	{
		const Vei2& gridPos = ScreenToGrid(screenPos);
		Tile& tile = TileAt(gridPos);

		if (!tile.IsRevealed())
		{
			tile.Reveal();
			if (tile.HasMeme())
			{
				isGameLost = true;
				gameoverSound.Play();
			}
			else if (tile.GetNeighborMemes() == 0)
			{
				for (int j = gridPos.y - 1; j <= gridPos.y + 1; j++)
				{
					for (int i = gridPos.x - 1; i <= gridPos.x + 1; i++)
					{
						if (j < 0 || j >= height || i < 0 || i >= width)
						{
							continue;
						}

						const Vei2 pos = { i, j };
						Reveal(GridToScreen(pos));
					}
				}
			}
		}
	}
}

void MemeField::Flag(const Vei2& screenPos)
{
	if (!isGameLost)
	{
		TileAt(ScreenToGrid(screenPos)).Flag();
	}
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

bool MemeField::IsGameWin() const
{
	int countHidden = 0;
	for (int i = 0; i < width * height; i++) {
		countHidden += !tiles[i].IsRevealed();
	}

	return countHidden == nMemes;
}

bool MemeField::IsGameLost() const
{
	return isGameLost;
}

void MemeField::FreeTiles()
{
	if (tiles != nullptr)
	{
		delete [] tiles;
		tiles = nullptr;
	}
}

Vei2 MemeField::ScreenToGrid(const Vei2& screenPos) const
{
	return Vei2((screenPos - topLeft) / SpriteCodex::tileSize);
}

Vei2 MemeField::GridToScreen(const Vei2& gridPos) const
{
	return Vei2(gridPos * SpriteCodex::tileSize) + topLeft;
}

MemeField::Tile::Tile(int neighborMemes)
	:
	neighborMemes(neighborMemes)
{
}

void MemeField::Tile::Draw(const Vei2& gridPos, bool isMemeRevealed, Graphics& gfx) const
{
	if (isMemeRevealed)
	{
		if (state == State::Flagged)
		{
			SpriteCodex::DrawTileButton(gridPos, gfx);
			SpriteCodex::DrawTileFlag(gridPos, gfx);
			if (!hasMeme)
			{
				SpriteCodex::DrawTileCross(gridPos, gfx);
			}
		}
		else if (state == State::Revealed)
		{
			if (hasMeme)
			{
				SpriteCodex::DrawTileBombRed(gridPos, gfx);
			}
			else
			{
				SpriteCodex::DrawTileNumber(neighborMemes, gridPos, gfx);
			}
		}
		else
		{
			if (hasMeme)
			{
				SpriteCodex::DrawTileBomb(gridPos, gfx);
			}
			else
			{
				SpriteCodex::DrawTileNumber(neighborMemes, gridPos, gfx);
			}
		}
	}
	else
	{
		if (state == State::Flagged)
		{
			SpriteCodex::DrawTileButton(gridPos, gfx);
			SpriteCodex::DrawTileFlag(gridPos, gfx);
		}
		else if (state == State::Hidden)
		{
			SpriteCodex::DrawTileButton(gridPos, gfx);
		}
		else
		{
			if (hasMeme)
			{
				SpriteCodex::DrawTileBomb(gridPos, gfx);
			}
			else
			{
				SpriteCodex::DrawTileNumber(neighborMemes, gridPos, gfx);
			}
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

int MemeField::Tile::GetNeighborMemes() const
{
	return neighborMemes;
}

void MemeField::Tile::SetNeighborMemes(int neighborMemes)
{
	this->neighborMemes = neighborMemes;
}
