#pragma once
#include "Raylib.h"
#include "Enemies.h"
#include <vector>
#include <cstdint>
#include <cmath>
#include <cassert>

// this algorithm is stolen from:
// https://github.com/matthias-research/pages/blob/master/tenMinutePhysics/11-hashing.html

// since I spent an entire day trying to figure out this algorithm, I will explain it to the best of my ability to save you time.
// The algorithm is spatial hashing collision that works by:
// 0. (conceptual) a collision grid is created by computing world coordinates to an integer grid of cells represented as i,j.
// 1. but the world is unbounded, so the collision grid is only computed for entities that need to be collidable.
// 2. an enemy at x,y is computed to be in cell i,j. then i,j is hashed to a slot k on the flat array, slots.
// 3. then that slot's enemy count is computed based on the number of enemies found to occupy that slot (in other words, found to occupy that world cell, by derivation to a hashed slot. hash collisions possible too). 
// 4. a running total is kept to provide a new start index to each slot.
// 5. index references to enemies to be collided are placed onto the shelf. the slot is a SECTION INDEX to the shelf.
// 6. as the slot stores its start, enemy count, and cursor, it can know where on the shelf its enemies are and where they end (via start index + enemy count)

// conceptually what we were going for was a list-of-lists where the list of slots would contain lists of enemies
// but for performance reasons the two flat arrays one indexing another is better. maybe. I don't know because I didn't test two versions

struct CollisionGridSlot {
	std::uint32_t enemyCount = 0;
	std::uint32_t start = 0;
	std::uint32_t cursor = 0;

	std::uint32_t end() const {
		return this->start + this->enemyCount;
	}
};

class CollisionGrid {
private:
	std::uint32_t tableSize;
	float spacing; // collision grid cell size
	std::vector<CollisionGridSlot> slots; // world cells of the collision grid hash to slots
	std::vector<uint32_t> shelf; // Enemies go on the shelf, grouped by sections, indexed by slots.

	std::vector<uint32_t> collisionCandidates; // possible colliders found during the query().

	// helper for positionToSlot. convert a world coordinate to an integer grid cell.
	int worldToCell(float coord) const {
		return static_cast<int>(std::floor(coord / this->spacing));
	}
	// helper for positionToSlot. hash the collision grid cell to a slot.
	std::uint32_t cellToSlot(int x, int y) const {
		std::uint32_t hash = (static_cast<std::uint32_t>(x) * 92837111u) ^ // in the original code example, this is called a "fantasy function". I don't know what that means I like to imagine it has a cool suit of armor and a big greatsword and lots of potions
			(static_cast<std::uint32_t>(y) * 689287499u);
		return hash % this->tableSize;
	}

	// convert a world position to a slot.
	// conceptual example: 1538.81,644.02 -> 32,13 -> slot[5] (not real math just imagine it hashes to 5)
	std::uint32_t positionToSlot(float x, float y) const {
		return this->cellToSlot(
			this->worldToCell(x),
			this->worldToCell(y)
		);
	}

public:
	// maxEnemies: 70,000 swordsmen, 20,000 wizards, 10,000 heavies. pass in from initialization
	// spacing should be 48.0f, but the compiler is complaining if I try to make it default so pass it in from GameScene
	CollisionGrid(float spacing, std::uint32_t maxEnemies) {
		this->spacing = spacing;
		this->tableSize = maxEnemies * 2;
		this->slots.resize(tableSize);
		this->shelf.resize(maxEnemies);

		this->collisionCandidates.reserve(5000); // should be plenty for any given query. maybe.
	}

	// call every frame to update the collision grid, before querying for any collisions.
	template <typename T>
	void update(const std::vector<T>& enemies) {
		// step zero: clear the slots
		for (auto i = 0u; i < this->slots.size(); ++i) {
			this->slots[i] = CollisionGridSlot{};
		}
		// step one: count the enemies in each slot.
		for (auto i = 0u; i < enemies.size(); ++i) {
			const auto slot = this->positionToSlot(enemies[i].x, enemies[i].y);
			this->slots[slot].enemyCount++; // there is an enemy in this slot. increment it
		}
		// step two: determine the start index of each slot
		std::uint32_t runningTotal = 0;
		for (auto i = 0u; i < this->slots.size(); ++i) {
			// keeping a running total of where this section begins and ends on the shelf
			this->slots[i].start = runningTotal; 
			this->slots[i].cursor = this->slots[i].start; // the cursor will run ahead of start to the end of this slot on the shelf.
			runningTotal += this->slots[i].enemyCount; // add the enemy count to the running total.
		}
		assert(runningTotal == enemies.size() && runningTotal <= this->shelf.size());
		// step 3. place the enemy onto the shelf at the cursor.
		for (auto i = 0u; i < enemies.size(); ++i) {
			const auto slot = this->positionToSlot(enemies[i].x, enemies[i].y);
			this->shelf[this->slots[slot].cursor] = i;
			this->slots[slot].cursor++;
		}
	};

	// search radius of 40 = bullet radius of 16 + skeleton heavy radius of 24. 
	// eventually this function must calculate search radius based on whatever the max radius of the biggest collider is
	const std::vector<uint32_t>& query(Vector2 colliderPosition, float searchRadius = 40.0f) {
		this->collisionCandidates.clear();
		int x0 = this->worldToCell(colliderPosition.x - searchRadius);
		int x1 = this->worldToCell(colliderPosition.x + searchRadius);
		int y0 = this->worldToCell(colliderPosition.y - searchRadius);
		int y1 = this->worldToCell(colliderPosition.y + searchRadius);

		for (int i = x0; i <= x1; i++) {
			for (int j = y0; j <= y1; j++) {
				const auto& slot = this->slots[this->cellToSlot(i, j)];
				for (auto k = slot.start; k < slot.end(); k++) {
					this->collisionCandidates.push_back(this->shelf[k]);
				}
			}
		}
		return this->collisionCandidates;
	};
};