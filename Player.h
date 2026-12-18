#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>

class Player {
private:
	Texture2D sprite;
	std::string spritePath = (static_cast<std::string>(Globals::artPath) + "survivor.png");
	float spriteOffset; // 32 px sprite so offset it by 16.

	float x;
	float y;

	float collisionRadius;
	float pickupRadius; // gem collection radius
	float moveSpeed;
	int health;
	int maxHealth;
	int xp;

	float moveSpeedLevelUpBonus;
	int healthLevelUpBonus;
	int xpToNextLevel;

public:
	Player() {
		this->sprite = LoadTexture(this->spritePath.c_str());
		this->spriteOffset = 16.0f;

		this->x = 0.0f;
		this->y = 0.0f;
		this->collisionRadius = 8.0f;
		this->pickupRadius = 200.0f;
		this->moveSpeed = 32.0f;
		this->health = 1000;
		this->maxHealth = 1000;
		this->xp = 0;

		this->moveSpeedLevelUpBonus = 8.0f;
		this->healthLevelUpBonus = 100;
		this->xpToNextLevel = 100;
	};

	~Player() {};

	Vector2 position() const {
		return Vector2{ this->x, this->y };
	}

	float collRadius() const {
		return this->collisionRadius;
	}

	void update(float deltaTime = GetFrameTime()) {
		if (IsKeyDown(KEY_W)) {
			this->y -= this->moveSpeed * deltaTime;
		}
		if (IsKeyDown(KEY_A)) {
			this->x -= this->moveSpeed * deltaTime;
		}
		if (IsKeyDown(KEY_S)) {
			this->y += this->moveSpeed * deltaTime;
		}
		if (IsKeyDown(KEY_D)) {
			this->x += this->moveSpeed * deltaTime;
		}
	}

	void draw() {
		DrawTextureV(this->sprite, Vector2{this->x - spriteOffset, this->y - spriteOffset}, WHITE);
	}
};