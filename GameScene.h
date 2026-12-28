#pragma once
#include "raylib.h"
#include "Globals.h"
#include "Player.h"
#include "Enemies.h"
#include "Bullet.h"
#include "CollisionGrid.h"
#include <string>
#include <vector>
#include <random>
#include <numbers>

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

	float timeElapsed; // game clock

	// player stuff
	Player player;
	Texture2D bulletSprite;
	std::string bulletPath = (static_cast<std::string>(Globals::artPath) + "gem.png"); // reuse the xp gem for bullets
	std::vector<Bullet> playerBullets;
	static constexpr int playerMaxBulletCount = 500;

	// collision. one grid per type.
	// no default constructor so we have to do this here.
	CollisionGrid collisionGridSwordsmen = CollisionGrid(48.0f, 70000);
	CollisionGrid collisionGridWizards = CollisionGrid(48.0f, 20000);
	CollisionGrid collisionGridHeavies = CollisionGrid(48.0f, 10000);

	// enemy stuff
	std::mt19937 spawnRand;
	// swordsman enemies
	std::vector<EnemySwordsman> swordsmen;
	Texture2D swordsmanSprite;
	std::string swordsmanSpritePath = (static_cast<std::string>(Globals::artPath) + "baddie1.png");
	static constexpr int maxSwordsmanCount = 70000;
	float swordsmanSpawnRate; // increase the spawn rate as the clock increases.
	float swordsmanSpawnTimer;

	void spawnSwordsman(float deltaTime, Vector2 playerPosition) {
		this->swordsmanSpawnTimer += deltaTime;
		// loop instead of if. with an if, it's only possible to spawn once per frame due to the timer reset.
		while (this->swordsmanSpawnTimer >= this->swordsmanSpawnRate) {
			if (this->swordsmen.size() < this->maxSwordsmanCount) {
				// make sure we have a fresh entity here and aren't reusing one.
				this->swordsmen.push_back(EnemySwordsman{});
				// determine spawn coordinate. no i have no idea what any of this math is.
				std::uniform_real_distribution<double> angleDistribution(0.0, 2.0 * std::numbers::pi);
				double angle = angleDistribution(this->spawnRand);
				float spawnDistance = ((std::sqrt(this->screenWidth * this->screenWidth + this->screenHeight * this->screenHeight) / 2) / this->camera.zoom) + 64; // add some padding to prevent popin
				//std::uniform_real_distribution<float> spawnDistanceSpreadRandom(0.0, 100.0); // add some spread to humanize the positions a bit
				//float spawnDistanceSpread = spawnDistanceSpreadRandom(this->spawnRand);

				this->swordsmen.back().x = playerPosition.x + cos(angle) * spawnDistance;
				this->swordsmen.back().y = playerPosition.y + sin(angle) * spawnDistance;

				this->swordsmanSpawnTimer -= this->swordsmanSpawnRate;
			} else {
				this->swordsmanSpawnTimer = 0;
				break;
			}
		}
	}

	void debugSpawnAllSwordsmen(Vector2 playerPosition) {
		while (this->swordsmen.size() < this->maxSwordsmanCount) {
			this->swordsmen.push_back(EnemySwordsman{});
			std::uniform_real_distribution<double> angleDistribution(0.0, 2.0 * std::numbers::pi);
			double angle = angleDistribution(this->spawnRand);
			float spawnDistance = ((std::sqrt(this->screenWidth * this->screenWidth + this->screenHeight * this->screenHeight) / 2) / this->camera.zoom) + 64; // add some padding to prevent popin
			this->swordsmen.back().x = playerPosition.x + cos(angle) * spawnDistance;
			this->swordsmen.back().y = playerPosition.y + sin(angle) * spawnDistance;
		}
	}

	void debugSpawnBullets(int amount) {
		for (int i = 0; i < amount; ++i) {
		Bullet b = {};
		b.fire(this->player.position(), Vector2(1, 0));
		this->playerBullets.push_back(b);
		}
	}

public:
	GameScene() {
		this->screenWidth = GetScreenWidth();
		this->screenHeight = GetScreenHeight();

		// https://www.raylib.com/examples/core/loader.html?name=core_2d_camera
		this->camera = { 0 };
		this->camera.target = { 0, 0 };
		this->camera.rotation = 0.0f;
		this->camera.zoom = 1.0f;
		this->camera.offset = { static_cast<float>(this->screenWidth / 2.0), static_cast<float>(this->screenHeight / 2.0) };

		// bg shader
		this->tiles = LoadTexture(this->tilePath.c_str());
		this->groundShader = LoadShader(0, this->shaderPath.c_str());
		// shader uniforms
		this->groundShaderCameraZoom = GetShaderLocation(this->groundShader, "cameraZoom"); // SHADER_UNIFORM_FLOAT
		this->groundShaderCameraTarget = GetShaderLocation(this->groundShader, "cameraTarget"); // SHADER_UNIFORM_VEC2 is compatible with raylib Vector2 so should be able to pass a pointer to this->camera.target
		this->groundShaderCameraOffset = GetShaderLocation(this->groundShader, "cameraOffset");
		this->groundShaderScreenHeight = GetShaderLocation(this->groundShader, "screenHeight"); // SHADER_UNIFORM_INT

		// clock
		this->timeElapsed = 0;

		// player stuff
		this->player = Player();
		this->bulletSprite = LoadTexture(this->bulletPath.c_str());
		this->playerBullets.reserve(this->playerMaxBulletCount);

		// enemy stuff
		this->spawnRand.seed(1649); // benchmark runs use a fixed seed so enemy spawns are consistent. For "real" gameplay use deltatime

		// skeleton swordsmen
		this->swordsmanSprite = LoadTexture(this->swordsmanSpritePath.c_str());
		// we have to allocate all our dudes up front so there's no vector resizing happening during gameplay.
		this->swordsmen.reserve(this->maxSwordsmanCount);
		this->swordsmanSpawnRate = 0.01f;
		this->swordsmanSpawnTimer = 0.0;

		// for performance testing
		//this->debugSpawnAllSwordsmen(this->player.position());
		//this->debugSpawnBullets(1000);
	};

	void update() {
		this->timeElapsed += GetFrameTime();

		if (IsKeyDown(KEY_ESCAPE)) {
			Globals::currentScene = Globals::scenes::MainMenu;
		}

		// player stuff
		this->player.update();
		// player requests firing
		if (this->player.currentState() == PlayerState::Shooting) {
			Vector2 direction = { 0.0f, 0.0f };
			int closestCandidate = -1;
			float closestDistance = std::numeric_limits<float>::infinity();

			for (int i = 0; i < this->swordsmen.size(); ++i) {
				float dx = this->swordsmen[i].x - this->player.position().x;
				float dy = this->swordsmen[i].y - this->player.position().y;
				float distance = dx * dx + dy * dy; // technically it's the square root but the result works anyway.
				if (distance < closestDistance) {
					closestCandidate = i;
					closestDistance = distance;
				}
			}

			// -1 means no enemies found. this probably wouldn't happen though.
			if (closestCandidate != -1) {
				direction.x = this->swordsmen[closestCandidate].x;
				direction.y = this->swordsmen[closestCandidate].y;
				Bullet b;
				b.fire(this->player.position(), Vector2(direction.x, direction.y));
				this->playerBullets.push_back(b);
			}
		}

		for (int i = 0; i < this->playerBullets.size(); ++i) {
			this->playerBullets[i].update(GetFrameTime());
		}
		// bullet removal pass
		std::erase_if(this->playerBullets, [](const Bullet &b) { return !b.alive; });

		// the naive collision check (player-to-enemy)
		for (int i = 0; i < this->swordsmen.size(); ++i) {
			float dx = this->swordsmen[i].x - this->player.position().x;
			float dy = this->swordsmen[i].y - this->player.position().y;
			float radii = this->swordsmen[i].collisionRadius + this->player.collRadius();
			if (dx * dx + dy * dy < radii * radii) {
				// the enemy must be alive to deal damage
				if (!(this->swordsmen[i].state == EnemyState::Defeated)) {
					this->player.damage(0);
				}
			}
		}

		// the naive collision check (enemy-to-bullet)
		//for (int i = 0; i < this->swordsmen.size(); ++i) {
		//	for (int j = 0; j < this->playerBullets.size(); ++j) {
		//		float dx = this->swordsmen[i].x - this->playerBullets[j].x;
		//		float dy = this->swordsmen[i].y - this->playerBullets[j].y;
		//		float radii = this->swordsmen[i].collisionRadius + this->playerBullets[j].collisionRadius;
		//		if (dx * dx + dy * dy < radii * radii) {
		//			// piercing bullets, so the bullet keeps going. we only update the enemy state.
		//			this->swordsmen[i].health -= this->playerBullets[j].damage;
		//			this->swordsmen[i].setDefeatDirection(this->playerBullets[j].direction);
		//		}
		//	}
		//}

		// bullet-to-enemy check via the collision grid.
		this->collisionGridSwordsmen.update(this->swordsmen); // rebuild the grid first before querying.
		for (int i = 0; i < this->playerBullets.size(); ++i) {
			const std::vector<uint32_t>& collisionCandidates = this->collisionGridSwordsmen.query(Vector2{this->playerBullets[i].x, this->playerBullets[i].y});
			for (int j = 0; j < collisionCandidates.size(); ++j) {
				auto& candidate = collisionCandidates[j];
				if (this->swordsmen[candidate].state != EnemyState::TakingDamage && this->swordsmen[candidate].state != EnemyState::Defeated) {
					float dx = this->swordsmen[candidate].x - this->playerBullets[i].x;
					float dy = this->swordsmen[candidate].y - this->playerBullets[i].y;
					float radii = this->swordsmen[candidate].collisionRadius + this->playerBullets[i].collisionRadius;
					if (dx * dx + dy * dy < radii * radii) {
						// piercing bullets, so the bullet keeps going. we only update enemy state.
						this->swordsmen[candidate].applyDamage(this->playerBullets[i].damage);
						this->swordsmen[candidate].setDefeatDirection(this->playerBullets[i].direction);
					}
				}
			}
		}

		// spawning enemies
		this->spawnSwordsman(GetFrameTime(), this->player.position());
		// updating
		if (this->swordsmen.size() != 0) {
			for (int i = 0; i < this->swordsmen.size(); ++i) {
				this->swordsmen[i].update(GetFrameTime(), this->player.position());
			}
		}
		
		// removal pass. go backwards
		for (int i = this->swordsmen.size() - 1; i > -1; --i) {
			if (!this->swordsmen.at(i).alive) {
				this->swordsmen.at(i) = this->swordsmen.back(); // copy the last live enemy to this slot
				this->swordsmen.pop_back();
			}
		}

		// camera updating.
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
		//DrawCircle(this->player.position().x, this->player.position().y, this->player.collRadius(), GREEN);
		for (int i = 0; i < this->playerBullets.size(); ++i) {
			DrawTexture(this->bulletSprite, this->playerBullets[i].x, this->playerBullets[i].y, DARKGRAY);
		}

		int swordsmanOffset = 16; // it's defined on the type but it's easier to just do this!
		for (int i = 0; i < this->swordsmen.size(); ++i) {
			if (this->swordsmen[i].state == EnemyState::Defeated || this->swordsmen[i].state == EnemyState::TakingDamage) {
				DrawTexture(this->swordsmanSprite, this->swordsmen[i].x - swordsmanOffset, this->swordsmen[i].y - swordsmanOffset, RED);
			} else {
				DrawTexture(this->swordsmanSprite, this->swordsmen[i].x - swordsmanOffset, this->swordsmen[i].y - swordsmanOffset, WHITE);
			}
			//DrawCircle(this->swordsmen[i].x, this->swordsmen[i].y, this->swordsmen[i].collisionRadius, RED);
		}

		EndMode2D();

		// UI STUFF

		// clock
		std::string time = std::to_string(this->timeElapsed);
		auto dot = time.find(".");
		time = time.substr(0, dot + 3); // 2 places past the decimal
		DrawText(time.c_str(), this->screenWidth / 2, 24, 64, WHITE);

		// fps counter
		DrawRectangle(2, 2, 110, 68, BLACK);
		DrawFPS(8, 8);

		// camera zoom lvl
		DrawText("camera zoom:", 8, 30, 16, WHITE);
		std::string cameraZoom = std::to_string(this->camera.zoom);
		DrawText(cameraZoom.c_str(), 8, 50, 16, WHITE);

		DrawText("swordsmen", 8, 236, 24, WHITE);
		DrawText(std::to_string(this->swordsmen.size()).c_str(), 8, 256, 24, WHITE);

		DrawText("player", 8, 300, 24, WHITE);
		DrawText((this->player.currentStateStr()).c_str(), 8, 320, 24, WHITE);

		DrawText("active bullets", 8, 360, 24, WHITE);
		DrawText(std::to_string(this->playerBullets.size()).c_str(), 8, 380, 24, WHITE);

		if (this->camera.zoom <= 0.2) {
			DrawText("(You)", (this->screenWidth / 2) - (MeasureText("(You)", 20) / 2), (this->screenHeight / 2) - 32, 20, RED);
		}

		EndDrawing();
	};
};