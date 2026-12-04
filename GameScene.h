#pragma once
#include "raylib.h"

class GameScene {
public:
	GameScene() {};

	void update() {
		if (IsKeyPressed(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}
	};

	void draw() {
		BeginDrawing();
		ClearBackground(DARKGREEN);
		EndDrawing();
	};
};