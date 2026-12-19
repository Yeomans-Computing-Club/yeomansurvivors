#pragma once
#include "raylib.h"
#include "Globals.h"
#include <string>
#include <cmath>

struct Bullet {
	float spriteOffset = 4; // 8x8 px sprite

	float x, y = 0;
	float collisionRadius = 16.0f;
	float moveSpeed = 480.0f;

	float lifetime = 0.0f;
	float maxLifetime = 10.0f;

	Vector2 direction = { 0.0f, 0.0f };

	float damage = 250.0f;

	bool alive = true;

	void fire(Vector2 start, Vector2 target) {
		this->x = start.x;
		this->y = start.y;

		float dx = target.x - start.x;
		float dy = target.y - start.y;

		float length = std::sqrt(dx * dx + dy *dy);
		// prevent divide by zero
		if (length < 0.001f) {
			// shoot in a default direction.
			this->direction.x = 1.0f;
			this->direction.y = 0.f;
			return;
		}

		this->direction.x = dx / length;
		this->direction.y = dy / length;
	}

	void update(float deltaTime = GetFrameTime()) {
		this->x += this->direction.x * this->moveSpeed * deltaTime;
		this->y += this->direction.y * this->moveSpeed * deltaTime;

		this->lifetime += deltaTime;

		if (this->lifetime >= this->maxLifetime) {
			this->alive = false;
		}
	}
};