#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>
#include <array>

//namespace Tiles {
//	// basic tiles:
//	Rectangle grass1 = { 0, 0, 16, 16 };
//	Rectangle grass2 = { 16, 0, 16, 16 };
//	Rectangle grass3 = { 32, 0, 16, 16 };
//	Rectangle grass4 = { 48, 0, 16, 16 };
//	Rectangle grassBlank = { 0, 96, 16, 16 }; // solid green
//	// detailed tiles
//	Rectangle pebbles = { 0, 16, 16, 16 };
//	Rectangle flowers = { 32, 16, 16, 16 };
//	Rectangle mushrooms = { 48, 16, 16, 16 };
//	Rectangle shrub = { 64, 16, 16, 16 };
//	Rectangle twig = { 80, 16, 16, 16 };
//	Rectangle bone = { 96, 16, 16, 16 };
//	// properties
//	int size = 16; // 16x16
//}

class GameScene {
private:
	Texture2D tiles;
	std::string tilePath = (static_cast<std::string>(Globals::artPath) + "tiles.png");

	Camera2D camera;

	Shader groundShader;
	std::string shaderPath = (static_cast<std::string>(Globals::shaderPath) + "ground.frag");
	// shader uniforms
	int groundShaderCameraZoom;
	int groundShaderCameraTarget;
	int groundShaderCameraOffset;
	int groundShaderScreenHeight;

	int screenWidth;
	int screenHeight;

	//int tileSeed = 123456789;

	// determine what tile to draw at this coord based on seed
	//Rectangle tileAt(int i, int j) {
	//	// these hash values are stolen from section 4.1 of Optimized Spatial Hashing for Collision Detection of Deformable Objects
	//	// by Matthias Teschner, Bruno Heidelberger, Matthias Muller, Danat Pomeranets, and Markus Gross.
	//	// even though this isn't spatial hashing for deformable objects I just like the numbers ok!!! ty guys!!!!
	//	unsigned int hash = (i * 73856093) ^ (j * 19349663) ^ (tileSeed * 83492791);

	//	int rand = hash % 100;
	//	if (rand < 99) {
	//		// choose a basic tile. shift the hash a little bit too
	//		unsigned int rand2 = (hash >> 8) % 6;
	//		switch (rand2) {
	//		case 0:
	//			return Tiles::grass1;
	//		case 1:
	//			return Tiles::grass2;
	//		case 2:
	//			return Tiles::grass3;
	//		case 3:
	//			return Tiles::grass4;
	//		case 4:
	//			return Tiles::grassBlank;
	//		default:
	//			return Tiles::grassBlank;
	//		}
	//	} else {
	//		unsigned int rand3 = (hash >> 7) % 7;
	//		switch (rand3) {
	//		case 0:
	//			return Tiles::pebbles;
	//		case 1:
	//			return Tiles::flowers;
	//		case 2:
	//			return Tiles::mushrooms;
	//		case 3:
	//			return Tiles::shrub;
	//		case 4:
	//			return Tiles::twig;
	//		case 5:
	//			return Tiles::bone;
	//		default:
	//			return Tiles::grassBlank;
	//		}
	//	}
	//};

public:
	GameScene() {

		this->screenWidth = GetScreenWidth();
		this->screenHeight = GetScreenHeight();

		this->tiles = LoadTexture(this->tilePath.c_str());

		// https://www.raylib.com/examples/core/loader.html?name=core_2d_camera
		this->camera = { 0 };
		this->camera.target = { 0, 0 };
		this->camera.rotation = 0.0f;
		this->camera.zoom = 1.0f;
		this->camera.offset = { static_cast<float>(this->screenWidth / 2.0), static_cast<float>(this->screenHeight / 2.0) };

		this->groundShader = LoadShader(0, this->shaderPath.c_str());
		// shader uniforms
		this->groundShaderCameraZoom = GetShaderLocation(this->groundShader, "cameraZoom"); // SHADER_UNIFORM_FLOAT
		this->groundShaderCameraTarget = GetShaderLocation(this->groundShader, "cameraTarget"); // SHADER_UNIFORM_VEC2 is compatible with raylib Vector2 so should be able to pass a pointer to this->camera.target
		this->groundShaderCameraOffset = GetShaderLocation(this->groundShader, "cameraOffset");
		this->groundShaderScreenHeight = GetShaderLocation(this->groundShader, "screenHeight"); // SHADER_UNIFORM_INT
	};

	void update() {
		if (IsKeyDown(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}
		if (IsKeyDown(KEY_W)) {
			this->camera.target.y -= 1.0f;
		}
		if (IsKeyDown(KEY_A)) {
			this->camera.target.x -= 1.0f;
		}
		if (IsKeyDown(KEY_S)) {
			this->camera.target.y += 1.0f;
		}
		if (IsKeyDown(KEY_D)) {
			this->camera.target.x += 1.0f;
		}
		this->camera.zoom = expf(logf(this->camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));
		// we need to update the shader values from here.
		SetShaderValue(this->groundShader, this->groundShaderCameraZoom, &this->camera.zoom, SHADER_UNIFORM_FLOAT);
		SetShaderValue(this->groundShader, this->groundShaderCameraTarget, &this->camera.target, SHADER_UNIFORM_VEC2);
		SetShaderValue(this->groundShader, this->groundShaderCameraOffset, &this->camera.offset, SHADER_UNIFORM_VEC2);
		SetShaderValue(this->groundShader, this->groundShaderScreenHeight, &this->screenHeight, SHADER_UNIFORM_INT);
	};

	void draw() {
		BeginDrawing();
		//ClearBackground(BLACK);

		// bg tiles
		BeginShaderMode(this->groundShader);
		// provide the tileset texture to the shader
		DrawTexturePro(this->tiles, {0, 0, 128, 128}, {0, 0, static_cast<float>(this->screenWidth), static_cast<float>(this->screenHeight)}, {0, 0}, 0, WHITE);
		EndShaderMode();

		BeginMode2D(this->camera);

		// determine screen space
		//Vector2 topLeft = GetScreenToWorld2D({ 0, 0 }, this->camera);
		//Vector2 bottomRight = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, this->camera);
		//float firstI = floor(topLeft.x / Tiles::size);
		//float lastI = floor(bottomRight.x / Tiles::size);
		//float firstJ = floor(topLeft.y / Tiles::size);
		//float lastJ = floor(bottomRight.y / Tiles::size);

		//int tilesThisFrame = 0;

		// draw bg tiles procedurally
		// +1 or -1 on bounds to draw 1 tile off edges
		//for (int i = firstI - 1; i < lastI + 1; i++) {
		//	for (int j = firstJ - 1; j < lastJ + 1; j++) {
		//		DrawTextureRec(this->tiles, this->tileAt(i, j), { static_cast<float>(i * Tiles::size), static_cast<float>(j * Tiles::size) }, WHITE);
		//		tilesThisFrame++;
		//	}
		//}

		DrawRectangle(0, 0, 128, 128, RED);

		EndMode2D();

		// fps counter
		DrawRectangle(2, 2, 88, 32, BLACK);
		DrawFPS(8, 8);

		// tiles on screen
		DrawRectangle(2, 64, 120, 72, BLACK);
		//DrawText("tiles:", 8, 68, 16, WHITE);
		//DrawText(std::to_string(tilesThisFrame).c_str(), 8, 84, 16, WHITE);

		// camera zoom lvl
		DrawText("camera zoom:", 8, 100, 16, WHITE);
		std::string cameraZoom = std::to_string(this->camera.zoom);
		DrawText(cameraZoom.c_str(), 8, 116, 16, WHITE);

		EndDrawing();
	};
};