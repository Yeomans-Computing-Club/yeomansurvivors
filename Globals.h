#pragma once

namespace Globals {
	inline bool quitGame = false;

	inline const char* artPath = "art/";
	
	enum scenes {
		MainMenu,
		Game
	};

	inline scenes currentScene = scenes::MainMenu;
}