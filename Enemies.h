#pragma once
#include "raylib.h"
#include "Player.h"
#include <cmath>

enum class EnemyState {
	Moving,
	Shooting,
	TakingDamage, // took a hit but is alive
	Defeated, // took a hit and is now dead, but not removed yet
};

struct EnemySwordsman {
	float spriteOffset = 16; // 32 px sprite so offset it by 16

	float x = 0.0f, y = 0.0f;
	float collisionRadius = 12.0f; // could be constexpr
	int health = 1;
	int maxHealth = 1; // could be constexpr
	float moveSpeed = 16.0f; // make static inline later

	// swordsmen and wizards only have 1 hp, so these aren't relevant now, but I might give them more HP later
	float timeSinceTookDamage = 0.0f;
	float timeUntilDamageInvulnEnd = 0.25f; // Give the enemy temporary invulnerability so a projectile doesn't damage it every frame

	float timeSinceDefeated = 0.0f;
	float timeUntilShouldRemove = 0.07f; // put enemy in a dying animation but don't set alive false until after this duration

	float defeatSpeed = 500.0f; // could be constexpr
	Vector2 defeatDirection = { 0.0, 0.0 }; // when in the DEFEATED state, push the enemy this way
	bool alive = true;

	EnemyState state = EnemyState::Moving;

	// set the defeat direction to the direction of the bullet.
	void setDefeatDirection(Vector2 direction) {
		this->defeatDirection.x = direction.x;
		this->defeatDirection.y = direction.y;
	};

	void applyDamage(int amount) {
		// skip if already taking damage
		if (this->state == EnemyState::TakingDamage) {
			return;
		}

		this->health -= amount;
		this->state = EnemyState::TakingDamage;
	}

	void update(float deltaTime, Vector2 playerPosition) {
		if (this->state == EnemyState::Moving) {
			// move to player
			float dx = playerPosition.x - this->x;
			float dy = playerPosition.y - this->y;
			float distance = std::sqrt(dx * dx + dy * dy);
			this->x += (dx / distance) * this->moveSpeed * deltaTime;
			this->y += (dy / distance) * this->moveSpeed * deltaTime;
		}

		if (this->state == EnemyState::TakingDamage) {
			this->timeSinceTookDamage += deltaTime;
			if (this->timeSinceTookDamage >= this->timeUntilDamageInvulnEnd) {
				this->state = EnemyState::Moving;
				this->timeSinceTookDamage = 0.0f;
			}
		}

		if (this->health <= 0) {
			this->state = EnemyState::Defeated;
		}

		if (this->state == EnemyState::Defeated) {
			this->x += defeatDirection.x * this->defeatSpeed * deltaTime;
			this->y += defeatDirection.y * this->defeatSpeed * deltaTime;

			this->timeSinceDefeated += deltaTime;

			if (this->timeSinceDefeated > this->timeUntilShouldRemove) {
				this->alive = false; // mark for removal pass.
			}
		}
	};
};

struct EnemyWizard {
	float spriteOffset = 16;

	float x = 0.0f, y = 0.0f;
	float collisionRadius = 12.0f;
	int health = 1;
	int maxHealth = 1;
	float moveSpeed = 5.0f; // make this static inline later

	float timeSinceTookDamage = 0.0f;
	float timeUntilDamageInvulnEnd = 0.25f;

	float timeSinceDefeated = 0.0f;
	float timeUntilShouldRemove = 0.07f;

	float defeatSpeed = 500.0f;
	Vector2 defeatDirection = { 0.0, 0.0 };

	bool alive = true;

	EnemyState state = EnemyState::Moving;

	float minDistanceFromPlayer = 250.0f;
	float maxDistanceFromPlayer = 750.0f;
	float fireballFireRate = 5.0f; // in seconds

	void setDefeatDirection(Vector2 direction) {
		this->defeatDirection.x = direction.x;
		this->defeatDirection.y = direction.y;
	};

	void applyDamage(int amount) {
		if (this->state == EnemyState::TakingDamage) {
			return;
		}

		this->health -= amount;
		this->state = EnemyState::TakingDamage;
	};

	void update(float deltaTime, Vector2 playerPosition) {
		// get in range
		// keep distance
		// shoot fireballs

		// check for damage/defeated
	}
};

struct EnemyHeavy {
	float spriteOffset = 32.0f; // he's 64 px

	float x = 0.0f, y = 0.0f;
	float collisionRadius = 24.0f;
	float attackRadius = 48.0f; // he's got a big sword so he should have reach
	int health = 500;
	int maxHealth = 500;
	float moveSpeed = 10.0f; // make this static inline later
	//float lungeSpeed = 30.0f; // for later: he can sprint toward the player when close enough.

	float timeSinceTookDamage = 0.0f;
	float timeUntilDamageInvulnEnd = 1.0f; // he should be tankier, so his invulnerability window is longer

	float timeSinceDefeated = 0.0f;
	float timeUntilShouldRemove = 0.07f;

	float defeatSpeed = 250.0f;
	Vector2 defeatDirection = { 0.0, 0.0 };
	bool alive = true;

	EnemyState state = EnemyState::Moving;

	void setDefeatDirection(Vector2 direction) {
		this->defeatDirection.x = direction.x;
		this->defeatDirection.y = direction.y;
	};

	void applyDamage(int amount) {
		if (this->state == EnemyState::TakingDamage) {
			return;
		}

		this->health -= amount;
		this->state = EnemyState::TakingDamage;
	}

	// it's exactly the same behavior that Swordsman has.
	// in a real game, we would do this right and not duplicate this code.
	void update(float deltaTime, Vector2 playerPosition) {
		if (this->state == EnemyState::Moving) {
			float dx = playerPosition.x - this->x;
			float dy = playerPosition.y - this->y;
			float distance = std::sqrt(dx * dx + dy * dy);
			this->x += (dx / distance) * this->moveSpeed * deltaTime;
			this->y += (dy / distance) * this->moveSpeed * deltaTime;
		}

		if (this->state == EnemyState::TakingDamage) {
			this->timeSinceTookDamage += deltaTime;
			if (this->timeSinceTookDamage >= this->timeUntilDamageInvulnEnd) {
				this->state = EnemyState::Moving;
				this->timeSinceTookDamage = 0.0f;
			}
		}

		if (this->health <= 0) {
			this->state = EnemyState::Defeated;
		}

		if (this->state == EnemyState::Defeated) {
			this->x += defeatDirection.x * this->defeatSpeed * deltaTime;
			this->y += defeatDirection.y * this->defeatSpeed * deltaTime;

			this->timeSinceDefeated += deltaTime;

			if (this->timeSinceDefeated > this->timeUntilShouldRemove) {
				this->alive = false;
			}
		}
	};

};