#include <iostream>
#include "raylib.h"
#include "MainMenuScene.h"
#include "GameScene.h"
#include "Globals.h"

// if this were not a demo we would get screen size correctly but I'm hardcoding for convenience
#define DESIRED_WIDTH 2560
#define DESIRED_HEIGHT 1440

// to do: 
// - the two other enemy types
// - picking up XP gems and levelling up
// - player weapon changes to new fire mode on level up
// - we still need the enemy spawning rate to ramp up over time (game intensity)
// - camera starts zoomed in and zooms out as intensity increases.
// assets still needed:
// - skeleton mage green fireball

int main() {
	InitWindow(320, 240, "Yeoman Survivors"); // 0, 0 doesn't work. create a working window first then resize it when it's known ready and valid
	SetTargetFPS(0);

	// OpenGL doesn't play nice with fullscreen and borderless is still just exclusive fullscreen so I cheat by making a window and putting it at 0,0
	// although I don't know how to make it display over the taskbar.
	if (IsWindowReady()) {
		SetWindowSize(DESIRED_WIDTH, DESIRED_HEIGHT);
		SetWindowPosition(0, 0);
		// for recording for the video, use this, but it is still exclusive fullscreen not borderless because OpenGL SUUUUCKS
		//ToggleBorderlessWindowed();
	}

	MainMenuScene mainMenu = MainMenuScene();
	GameScene gameScene = GameScene();

	while (!Globals::quitGame) {
		//BeginDrawing();
		//ClearBackground(RAYWHITE);
		//DrawText("Congrats! You created your first window!", GetScreenWidth() / 2, GetScreenHeight() / 2, 20, BLACK);
		//EndDrawing();

		if (Globals::currentScene == Globals::scenes::MainMenu) {
			mainMenu.update();
			mainMenu.draw();
		}

		if (Globals::currentScene == Globals::scenes::Game) {
			gameScene.update();
			gameScene.draw();
		}
	}

	CloseWindow();
}