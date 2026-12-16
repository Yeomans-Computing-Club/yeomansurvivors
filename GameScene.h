#pragma once
#include "raylib.h"
#include "Globals.h"
#include "Player.h"
#include <string>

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

	Player player;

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

		this->player = Player();
	};

	void update() {
		if (IsKeyDown(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}

		this->player.update();

		this->camera.zoom = expf(logf(this->camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));
		this->camera.target = this->player.position();

		// we need to update the shader values from here.
		SetShaderValue(this->groundShader, this->groundShaderCameraZoom, &this->camera.zoom, SHADER_UNIFORM_FLOAT);
		SetShaderValue(this->groundShader, this->groundShaderCameraTarget, &this->camera.target, SHADER_UNIFORM_VEC2);
		SetShaderValue(this->groundShader, this->groundShaderCameraOffset, &this->camera.offset, SHADER_UNIFORM_VEC2);
		SetShaderValue(this->groundShader, this->groundShaderScreenHeight, &this->screenHeight, SHADER_UNIFORM_INT);
	};

	void draw() {
		BeginDrawing();

		// bg tiles
		BeginShaderMode(this->groundShader);
		// provide the tileset texture to the shader
		DrawTexturePro(this->tiles, {0, 0, 128, 128}, {0, 0, static_cast<float>(this->screenWidth), static_cast<float>(this->screenHeight)}, {0, 0}, 0, WHITE);
		EndShaderMode();

		BeginMode2D(this->camera);

		this->player.draw();

		EndMode2D();

		// fps counter
		DrawRectangle(2, 2, 110, 68, BLACK);
		DrawFPS(8, 8);

		// camera zoom lvl
		DrawText("camera zoom:", 8, 30, 16, WHITE);
		std::string cameraZoom = std::to_string(this->camera.zoom);
		DrawText(cameraZoom.c_str(), 8, 50, 16, WHITE);

		if (this->camera.zoom <= 0.2) {
			DrawText("(You)", (this->screenWidth / 2) - (MeasureText("(You)", 20) / 2), (this->screenHeight / 2) - 32, 20, RED);
		}

		EndDrawing();
	};
};