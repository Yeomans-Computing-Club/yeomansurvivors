#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>
#include <array>

namespace Tiles {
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
}

class GameScene {
private:
	Texture2D tiles;
	std::string tilePath = (static_cast<std::string>(Globals::artPath) + "tiles.png");

	int tileSeed = 123456789;
	static const int tileCount = 11;
	std::array<Rectangle, tileCount> tileList = { Tiles::grass1, Tiles::grass2, Tiles::grass3, Tiles::grass4, Tiles::grassBlank, 
		Tiles::pebbles, Tiles::flowers, Tiles::mushrooms, Tiles::shrub, Tiles::twig, Tiles::bone };

	// determine what tile to draw at this coord based on seed
	Rectangle tileAt(int i, int j) {
		// these hash values are stolen from section 4.1 of Optimized Spatial Hashing for Collision Detection of Deformable Objects
		// by Matthias Teschner, Bruno Heidelberger, Matthias Muller, Danat Pomeranets, and Markus Gross.
		// even though this isn't spatial hashing for deformable objects I just like the numbers ok!!! ty guys!!!!
		unsigned int hash = (i * 73856093) ^ (j * 19349663) ^ (tileSeed * 83492791);

		int rand = hash % 100;
		if (rand < 99) {
			// choose a basic tile. shift the hash a little bit too
			unsigned int rand2 = (hash >> 8) % 6;
			switch (rand2) {
			case 0:
				return Tiles::grass1;
			case 1:
				return Tiles::grass2;
			case 2:
				return Tiles::grass3;
			case 3:
				return Tiles::grass4;
			case 4:
				return Tiles::grassBlank;
			default:
				return Tiles::grassBlank;
			}
		} else {
			unsigned int rand3 = (hash >> 7) % 7;
			switch (rand3) {
			case 0:
				return Tiles::pebbles;
			case 1:
				return Tiles::flowers;
			case 2:
				return Tiles::mushrooms;
			case 3:
				return Tiles::shrub;
			case 4:
				return Tiles::twig;
			case 5:
				return Tiles::bone;
			default:
				return Tiles::grassBlank;
			}
		}
	};

public:
	GameScene() {
		this->tiles = LoadTexture(this->tilePath.c_str());
	};

	void update() {
		if (IsKeyPressed(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}
	};

	void draw() {
		BeginDrawing();
		ClearBackground(BLACK);

		// procedural tiles
		for (int i = 0; i < GetScreenWidth() / 16; i++) {
			for (int j = 0; j < GetScreenHeight() / 16; j++) {
				DrawTextureRec(tiles, this->tileAt(i, j), {static_cast<float>(i * 16), static_cast<float>(j * 16)}, WHITE);
			}
		}

		// fps counter
		DrawRectangle(2, 2, 88, 32, BLACK);
		DrawFPS(8, 8);

		EndDrawing();
	};
};