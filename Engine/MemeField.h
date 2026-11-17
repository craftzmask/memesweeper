#pragma once
#include "Graphics.h"

class MemeField
{
private:
	class Tile
	{
	public:
		enum class State
		{
			Hidden,
			Revealed,
			Flagged
		};
	
	public:
		bool HasMeme() const;
		void SetMeme();

	private:
		bool hasMeme = false;
		State state = State::Hidden;
	};

public:
	void Draw(Graphics& gfx) const;
	void SpawnMemes();
	RectI GetRect() const;
	const Tile& TileAt(const Vei2& gridPos) const;
	Tile& TileAt(const Vei2& gridPos);

private:
	static constexpr int nMemes = 40;
	static constexpr int width = 40;
	static constexpr int height = 30;
	Vei2 gridPos = { 0, 0 };
	Tile tiles[width * height];
};