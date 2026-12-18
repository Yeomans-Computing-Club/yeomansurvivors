#pragma once
#include "raylib.h"
#include "Player.h"
#include <cmath>

struct EnemySwordsman {
	float spriteOffset = 16; // 32 px sprite so offset it by 16

	float x, y = 0;
	float collisionRadius = 12.0f;
	int health = 1;
	int maxHealth = 1;
	float moveSpeed = 16.0f;

	bool alive = true;

	void update(float deltaTime, Vector2 playerPosition) {
		// move to player
		float dx = playerPosition.x - this->x;
		float dy = playerPosition.y - this->y;
		float distance = std::sqrt(dx * dx + dy * dy);
		//float dx = dx / distance;
		//float dy = dy / distance;
		this->x += (dx / distance) * this->moveSpeed * deltaTime;
		this->y += (dy / distance) * this->moveSpeed * deltaTime;

		// check for damage/defeated
		if (this->health < this->maxHealth) {
			this->alive = false;
		}
	};
};

struct EnemyWizard {
	float spriteOffset = 16;

	float x, y = 0;
	float collisionRadius = 12.0f;
	int health = 1;
	int maxHealth = 1;
	float moveSpeed = 5.0f;

	bool alive = true;

	float minDistanceFromPlayer = 250.0f;
	float maxDistanceFromPlayer = 750.0f;
	float fireballFireRate = 5.0f; // in seconds

	void update(Player* player) {
		// get in range
		// keep distance
		// shoot fireballs

		// check for damage/defeated
	}
};

struct EnemyHeavy {
	float spriteOffset = 32.0f; // he's 64 px

	float x, y = 0;
	float collisionRadius = 48.0f; // he's got a big sword so he should have reach
	int health = 500;
	int maxHealth = 500;
	float moveSpeed = 10.0f;

	bool alive = true;

	void update(Player* player) {
		// move to player

		// check for damage/defeated
	};

};