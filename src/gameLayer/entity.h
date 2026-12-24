#pragma once 

#include <physics.h>
#include <raylib.h>
#include <random>
#include <memory>
#include <unordered_map>
#include <gameMap.h>



struct GameMap;
struct AssetManager;
struct EntityHolder;

enum EntityType
{
	EntityType_Player = 0,
	EntityType_Slime,
	EntityType_DroppedItem,

};

struct EntityUpdateData
{
	const GameMap& map;

	Vector2 playerPosition = {};

	std::ranlux24_base &rng;
	EntityHolder &entityHolder;

	std::uint64_t ownId = 0;

};

struct Entity
{
	PhysicalEntity physics;

	float life = 1.0f;
	float hitFlashTimer = 0.0f;
	float outOfRangeTimer = 0.0f;

	bool hittable = false;
	bool isEnemy = false;

	virtual ~Entity() = default;

    // Shared functionality (non-virtual)

	Vector2 &getPosition()
	{
		return physics.transform.pos;
	}

	void teleport(Vector2 pos)
	{
		physics.teleport(pos);
	}

	void onHit()
    {
        hitFlashTimer = 0.25f;
    }

    void updateHitFlash(float deltaTime)
    {
        hitFlashTimer = std::max(0.0f, hitFlashTimer - deltaTime);
    }

	void takeDamage(int damage)
	{
		if (!hittable)
			return;

		life -= damage;
		hitFlashTimer = 0.15f;
	}

    Color getSpriteTint() const
    {
        return hitFlashTimer > 0.0f ? RED : WHITE;
    }
	
	// cpp: When this function is called through a base-class pointer or reference, execute the implementation belonging to the actual object type
	virtual void render(AssetManager &assetManager) = 0;

	virtual bool update(float deltaTime, EntityUpdateData entityUpdateData) = 0;

	virtual int getEntityType() = 0;

	virtual float getMaxLife() = 0;

	
};
