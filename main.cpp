#include <iostream>
#include "raylib.h"

// if this were not a demo we would get screen size correctly but I'm hardcoding for convenience
#define DESIRED_WIDTH 2560
#define DESIRED_HEIGHT 1440

// to do: Scenes (main menu scene and basic game scene
// assets (player sprite, gem sprite, 3 enemy sprites, map tiles)
// 1. scene switching 2. input and moving around 3. enemy spawning with intensity ramp 4. weapons and shooting...

int main() {
	InitWindow(320, 240, "Yeoman Survivors"); // 0, 0 doesn't work. create a working window first then resize it when it's known ready and valid
	SetTargetFPS(60);

	// OpenGL doesn't play nice with fullscreen and borderless is still just exclusive fullscreen so I cheat by making a window and putting it at 0,0
	// although I don't know how to make it display over the taskbar.
	if (IsWindowReady()) {
		SetWindowSize(DESIRED_WIDTH, DESIRED_HEIGHT);
		SetWindowPosition(0, 0);
		// for recording for the video, use this, but it is still exclusive fullscreen not borderless because OpenGL SUUUUCKS
		//ToggleBorderlessWindowed();
	}

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);
		DrawText("Congrats! You created your first window!", GetScreenWidth() / 2, GetScreenHeight() / 2, 20, BLACK);
		EndDrawing();
	}

	CloseWindow();
}