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
		Tile() = default;
		Tile(int neighborMemes);
		void Draw(const Vei2& gridPos, bool isMemeRevealed, Graphics& gfx) const;
		bool HasMeme() const;
		bool IsRevealed() const;
		void SetMeme();
		void Reveal();
		void Flag();
		void SetNeighborMemes(int nMemes);

	private:
		bool hasMeme = false;
		State state = State::Hidden;
		int neighborMemes = 0;
	};

public:
	MemeField(int nMemes);
	void Draw(Graphics& gfx) const;
	RectI GetRect() const;
	const Tile& TileAt(const Vei2& gridPos) const;
	void Reveal(const Vei2& screenPos);
	void Flag(const Vei2& screenPos);
	Tile& TileAt(const Vei2& gridPos);
	bool Contains(const Vei2& point) const;
	int CountMemes(const Vei2& gridPos) const;
	bool IsMemeRevealed(const Vei2& screenPos) const;

private:
	int nMemes = 10;
	static constexpr int width = 40;
	static constexpr int height = 30;
	Vei2 startGridPos = { 0, 0 };
	Tile tiles[width * height];
	bool isMemeRevealed = false;
};