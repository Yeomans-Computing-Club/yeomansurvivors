#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>
#include <array>

class GameScene {
private:
	Texture2D tiles;
	std::string tilePath = (static_cast<std::string>(Globals::artPath) + "tiles.png");

	int tileSeed = 123456789;
	static const int tileCount = 100;
	std::array<Rectangle, tileCount> tileList;

	// determine what tile to draw at this coord based on seed
	int tileAt(int i, int j) {
		// these hash values are stolen from section 4.1 of Optimized Spatial Hashing for Collision Detection of Deformable Objects
		// by Matthias Teschner, Bruno Heidelberger, Matthias Muller, Danat Pomeranets, and Markus Gross. ty guys!!!!
		unsigned int hash = (i * 73856093) ^ (j * 19349663) ^ (tileSeed * 83492791);
		return static_cast<int>(hash % this->tileCount);
	};

public:
	GameScene() {
		this->tiles = LoadTexture(this->tilePath.c_str());
		// basic tiles:
		Rectangle grass1 = { 0, 0, 16, 16 };
		Rectangle grass2 = { 16, 0, 16, 16 };
		Rectangle grass3 = { 32, 0, 16, 16 };
		Rectangle grass4 = { 48, 0, 16, 16 };
		Rectangle grassBlank = { 0, 96, 16, 16 }; // solid green
		// detailed tiles
		Rectangle pebbles = { 0, 16, 16, 16 };
		Rectangle flowers = { 32, 16, 16, 16 };
		Rectangle mushrooms = { 48, 16, 16, 16 };
		Rectangle shrub = { 64, 16, 16, 16 };
		Rectangle twig = { 80, 16, 16, 16 };
		Rectangle bone = { 96, 16, 16, 16 };

		for (int i = 0; i < 100; i++) {
			if (i <= 30) {
				this->tileList[i] = grassBlank;
			};
			if (i > 30 && i <= 50) {
				this->tileList[i] = grass2;
			};
			if (i > 50 && i <= 70) {
				this->tileList[i] = grass3;
			};
			if (i > 70 && i < 94) {
				this->tileList[i] = grass4;
			};
			this->tileList[94] = pebbles;
			this->tileList[95] = flowers;
			this->tileList[96] = mushrooms;
			this->tileList[97] = shrub;
			this->tileList[98] = grass1;
			this->tileList[99] = twig;
		}
	};

	void update() {
		if (IsKeyPressed(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}
	};

	void draw() {
		BeginDrawing();
		ClearBackground(BLACK);

		for (int i = 0; i < GetScreenWidth() / 16; i++) {
			for (int j = 0; j < GetScreenHeight() / 16; j++) {
				DrawTextureRec(tiles, this->tileList[this->tileAt(i, j)], {static_cast<float>(i * 16), static_cast<float>(j * 16)}, WHITE);
			}
		}

		DrawRectangle(2, 2, 88, 32, BLACK);
		DrawFPS(8, 8);

		EndDrawing();
	};
};