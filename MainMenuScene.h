#pragma once
#include "raylib.h"
#include "Globals.h"

class MainMenuScene {
private:
	int screenWidth;
	int screenHeight;
	int middleX;
	int middleY;

	const char* title = "Yeoman Survivors :)";
	int titleWidth;
	int titleSize = 40; // font pt size

	const char* startGame = "Start Game";
	int startGameWidth;
	int startGameSize = 20;
	Rectangle startBounds = { 0.0, 0.0, 0.0, 0.0 };

	const char* quitGame = "Quit";
	int quitGameWidth;
	int quitGameSize = 20;
	Rectangle quitBounds = { 0.0, 0.0, 0.0, 0.0 };

public:

	MainMenuScene() {
		this->screenWidth = GetScreenWidth();
		this->screenHeight = GetScreenHeight();
		this->middleX = this->screenWidth / 2;
		this->middleY = this->screenHeight / 2;

		this->titleWidth = MeasureText(this->title, this->titleSize);
		this->startGameWidth = MeasureText(this->startGame, this->startGameSize);
		this->quitGameWidth = MeasureText(this->quitGame, this->quitGameWidth);

		this->startBounds = { static_cast<float>(this->middleX - this->startGameWidth / 2), static_cast<float>(this->middleY - (this->screenHeight / 4 - 120)), static_cast<float>(this->startGameWidth), 20.0 };
		this->quitBounds = { static_cast<float>(this->middleX - this->quitGameWidth / 2), static_cast<float>(this->middleY - (this->screenHeight / 4 - 180)), static_cast<float>(this->quitGameWidth), 20.0 };
	};

	void update() {

		if (IsMouseButtonDown(0)) {
			if (CheckCollisionPointRec(GetMousePosition(), this->startBounds)) {
				Globals::currentScene = Globals::scenes::Game;
			}

			if (CheckCollisionPointRec(GetMousePosition(), this->quitBounds)) {
				Globals::quitGame = true;
			}
		}
	};

	void draw() {
		BeginDrawing();
		ClearBackground(DARKGRAY);

		DrawText(this->title, this->middleX - (this->titleWidth / 2), this->middleY - (this->screenHeight / 4), this->titleSize, RAYWHITE);
		DrawText(this->startGame, this->middleX - (this->startGameWidth / 2), this->middleY - (this->screenHeight / 4 - 120), this->startGameSize, RAYWHITE);
		DrawText(this->quitGame, this->middleX - (this->quitGameWidth / 2), this->middleY - (this->screenHeight / 4 - 180), this->quitGameSize, RAYWHITE);

		// visualize the button bounds
		//DrawRectangleRec(this->startBounds, BLUE);
		//DrawRectangleRec(this->quitBounds, RED);

		EndDrawing();
	}
};