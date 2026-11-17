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

	private:
		bool hasMeme = false;
		State state = State::Hidden;
	};

public:
	void Draw(Graphics& gfx) const;
	RectI GetRect() const;

private:
	static constexpr int width = 40;
	static constexpr int height = 30;
	Vei2 gridPos = { 0, 0 };
	Tile tiles[width * height];
};