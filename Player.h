#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>

// we don't have a state for moving + shooting or taking damage + shooting simultaneously
typedef enum PlayerState {
	STANDING_STILL,
	MOVING,
	SHOOTING,
	TAKING_DAMAGE
};

class Player {
private:
	Texture2D sprite;
	std::string spritePath = (static_cast<std::string>(Globals::artPath) + "survivor.png");
	float spriteOffset; // 32 px sprite so offset it by 16.

	float x;
	float y;

	PlayerState state;

	float collisionRadius;
	float pickupRadius; // gem collection radius
	float moveSpeed;
	int health;
	int maxHealth;
	int xp;
	float weaponFireRate;
	float weaponCooldown;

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
		this->weaponFireRate = 0.5f;
		this->weaponCooldown = 0.0f;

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

	PlayerState currentState() const {
		return this->state;
	}

	std::string currentStateStr() const {
		switch (this->state) {
		case PlayerState::STANDING_STILL:
			return "standing";
		case PlayerState::MOVING:
			return "moving";
		case PlayerState::SHOOTING:
			return "shooting";
		case PlayerState::TAKING_DAMAGE:
			return "taking damage";
		default:
			return "something went wrong";
		}
	}

	void damage(int amount = 0) {
		this->health -= amount;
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

		if (IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D)) {
			this->state = PlayerState::MOVING;
		} else {
			this->state = PlayerState::STANDING_STILL;
		}

		this->weaponCooldown += deltaTime;
		if (this->weaponCooldown > this->weaponFireRate) {
			// request bullet spawn
			this->state = PlayerState::SHOOTING;
			// reset
			this->weaponCooldown = 0.0f;
		}
	}

	void draw() {
		DrawTextureV(this->sprite, Vector2{this->x - spriteOffset, this->y - spriteOffset}, WHITE);
	}
};