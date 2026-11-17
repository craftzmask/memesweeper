#include "MemeField.h"
#include "SpriteCodex.h"

void MemeField::Draw(Graphics& gfx) const
{
	gfx.DrawRect(GetRect(), SpriteCodex::baseColor);
	for (int y = gridPos.y; y < height; y++)
	{
		for (int x = gridPos.x; x < width; x++)
		{
			const Vei2 gridLoc = { x, y };
			SpriteCodex::DrawTileButton(gridLoc * SpriteCodex::tileSize, gfx);
		}
	}
}

RectI MemeField::GetRect() const
{
	return RectI(gridPos, width * SpriteCodex::tileSize, height * SpriteCodex::tileSize);
}
