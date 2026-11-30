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
		int GetNeighborMemes() const;
		void SetNeighborMemes(int nMemes);

	private:
		bool hasMeme = false;
		State state = State::Hidden;
		int neighborMemes = 0;
	};

public:
	MemeField(const Vei2& topLeft, int nMemes);
	void Draw(Graphics& gfx) const;
	RectI GetRect() const;
	const Tile& TileAt(const Vei2& gridPos) const;
	void Reveal(const Vei2& screenPos);
	void Flag(const Vei2& screenPos);
	Tile& TileAt(const Vei2& gridPos);
	bool Contains(const Vei2& point) const;
	int CountMemes(const Vei2& gridPos) const;
	bool IsMemeRevealed(const Vei2& screenPos) const;
	bool IsGameWin() const;

private:
	Vei2 ScreenToGrid(const Vei2& screenPos) const;
	Vei2 GridToScreen(const Vei2& gridPos) const;

private:
	int nMemes = 3;
	static constexpr int width = 10;
	static constexpr int height = 5;
	static constexpr int borderWidth = 10;
	Vei2 topLeft;
	Tile tiles[width * height];
	bool isMemeRevealed = false;
};