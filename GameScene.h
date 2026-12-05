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
	// properties
	int size = 16; // 16x16
}

class GameScene {
private:
	Texture2D tiles;
	std::string tilePath = (static_cast<std::string>(Globals::artPath) + "tiles.png");

	Camera2D camera;

	int tileSeed = 123456789;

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

		// https://www.raylib.com/examples/core/loader.html?name=core_2d_camera
		this->camera = { 0 };
		this->camera.target = { 0, 0 };
		this->camera.rotation = 0.0f;
		this->camera.zoom = 1.0f;
	};

	void update() {
		if (IsKeyDown(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}
		if (IsKeyDown(KEY_W)) {
			this->camera.offset.y += 10.0f;
		}
		if (IsKeyDown(KEY_A)) {
			this->camera.offset.x += 10.0f;
		}
		if (IsKeyDown(KEY_S)) {
			this->camera.offset.y -= 10.0f;
		}
		if (IsKeyDown(KEY_D)) {
			this->camera.offset.x -= 10.0f;
		}
		this->camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));
	};

	void draw() {
		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode2D(this->camera);

		// determine screen space
		Vector2 topLeft = GetScreenToWorld2D({ 0, 0 }, camera);
		Vector2 bottomRight = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, camera);
		float firstI = floor(topLeft.x / Tiles::size);
		float lastI = floor(bottomRight.x / Tiles::size);
		float firstJ = floor(topLeft.y / Tiles::size);
		float lastJ = floor(bottomRight.y / Tiles::size);

		// draw bg tiles procedurally
		for (int i = firstI; i < lastI; i++) {
			for (int j = firstJ; j < lastJ; j++) {
				DrawTextureRec(tiles, this->tileAt(i, j), { static_cast<float>(i * Tiles::size), static_cast<float>(j * Tiles::size) }, WHITE);
			}
		}

		EndMode2D();

		// fps counter
		DrawRectangle(2, 2, 88, 32, BLACK);
		DrawFPS(8, 8);

		EndDrawing();
	};
};