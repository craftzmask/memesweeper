/****************************************************************************************** 
 *	Chili DirectX Framework Version 16.07.20											  *	
 *	Game.cpp																			  *
 *	Copyright 2016 PlanetChili.net <http://www.planetchili.net>							  *
 *																						  *
 *	This file is part of The Chili DirectX Framework.									  *
 *																						  *
 *	The Chili DirectX Framework is free software: you can redistribute it and/or modify	  *
 *	it under the terms of the GNU General Public License as published by				  *
 *	the Free Software Foundation, either version 3 of the License, or					  *
 *	(at your option) any later version.													  *
 *																						  *
 *	The Chili DirectX Framework is distributed in the hope that it will be useful,		  *
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of						  *
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the						  *
 *	GNU General Public License for more details.										  *
 *																						  *
 *	You should have received a copy of the GNU General Public License					  *
 *	along with The Chili DirectX Framework.  If not, see <http://www.gnu.org/licenses/>.  *
 ******************************************************************************************/
#include "MainWindow.h"
#include "Game.h"
#include "SpriteCodex.h"

Game::Game(MainWindow& wnd)
	:
	wnd(wnd),
	gfx(wnd),
	gameoverSound(L"Engine_spayed.wav"),
	menu({ gfx.GetRect().GetCenter().x, 200 })
{
}

void Game::Go()
{
	gfx.BeginFrame();	
	UpdateModel();
	ComposeFrame();
	gfx.EndFrame();
}

void Game::UpdateModel()
{
	if (state == State::Memesweeper && (memeField->IsGameLost() || memeField->IsGameWin()))
	{
		if (wnd.kbd.KeyIsPressed(VK_RETURN))
		{
			state = State::SelectionMenu;
			memeField->FreeTiles();
			delete memeField;
			memeField = nullptr;
		}
	}

	while (!wnd.mouse.IsEmpty())
	{
		const Mouse::Event e = wnd.mouse.Read();
		if (state == State::Memesweeper)
		{
			if (!memeField->IsGameWin() && !memeField->IsGameLost())
			{
				const Vei2 mousePos = e.GetPos();
				if (memeField->Contains(mousePos))
				{
					if (e.GetType() == Mouse::Event::Type::LPress)
					{
						memeField->Reveal(mousePos);
						if (memeField->IsGameLost())
						{
							gameoverSound.Play();
						}
					}

					if (e.GetType() == Mouse::Event::Type::RPress)
					{
						memeField->Flag(mousePos);
					}
				}
			}
		}
		else
		{
			const SelectionMenu::Size s = menu.ProcessMouse(e);
			Vei2 center = gfx.GetRect().GetCenter();
			switch (s)
			{
			case SelectionMenu::Size::Small:
				memeField = new MemeField(center, 4, 8, 4);
				state = State::Memesweeper;
				break;
			case SelectionMenu::Size::Medium:
				memeField = new MemeField(center, 10, 14, 7);
				state = State::Memesweeper;
				break;
			case SelectionMenu::Size::Large:
				memeField = new MemeField(center, 20, 20, 10);
				state = State::Memesweeper;
				break;
			}
		}
	}
}

void Game::ComposeFrame()
{
	if (state == State::Memesweeper)
	{
		memeField->Draw(gfx);
		if (memeField->IsGameWin())
		{
			SpriteCodex::DrawWin(Vei2(Graphics::ScreenWidth / 2, Graphics::ScreenHeight / 2), gfx);
		}
	}
	else
	{
		menu.Draw(gfx);
	}
}
