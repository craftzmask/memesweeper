#pragma once
#include "Graphics.h"
#include "RectI.h"
#include "Vei2.h"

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
		void Draw(const Vei2& gridPos, Graphics& gfx) const;
		bool HasMeme() const;
		void SetMeme();
		void Reveal();
		void Flag();

	private:
		bool hasMeme = false;
		State state = State::Hidden;
	};

public:
	void Draw(Graphics& gfx) const;
	void SpawnMemes();
	RectI GetRect() const;
	const Tile& TileAt(const Vei2& gridPos) const;
	void Reveal(const Vei2& screenPos);
	void Flag(const Vei2& screenPos);
	Tile& TileAt(const Vei2& gridPos);
	bool Contains(const Vei2& point) const;

private:
	static constexpr int nMemes = 40;
	static constexpr int width = 40;
	static constexpr int height = 30;
	Vei2 startGridPos = { 0, 0 };
	Tile tiles[width * height];
};