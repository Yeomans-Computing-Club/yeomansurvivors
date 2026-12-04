#pragma once

namespace Globals {
	inline bool quitGame = false;
	
	enum scenes {
		MainMenu,
		Game
	};

	scenes currentScene = scenes::MainMenu;
}