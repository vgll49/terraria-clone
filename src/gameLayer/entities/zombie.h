#pragma once

#include <physics.h>
#include <raylib.h>
#include <random>
#include <entityAnimation.h>
#include <entity.h>

struct AssetManager;


struct Zombie : Entity
{
	static constexpr int maxClimbHeight{2};

	int currentState = STATE_WALKING;
	std::vector<TilePos> currentPath;

	float spawnStateTimer {1.0f};
    float changeStateTimer = 1;
	float dirTimer{0.0f};
	float moveSpeed{0.0f};
	int dir{1};


    bool canReachPlayer = false;

	Zombie()
	{
		physics.transform.w = 0.9f;
		physics.transform.h = 1.8f;

		life = getMaxLife();
		hittable = true; 
		isEnemy = true;
		
	}

	EntityAnimation animation;

	Vector2 &getPosition()
	{
		return physics.transform.pos;
	}

	void render(AssetManager &assetManager) override;

	bool update(float deltaTime, EntityUpdateData entityUpdateData) override;

	int getEntityType() { return EntityType_Slime; }

	float getMaxLife() { return 20; };

	void followPath(float deltaTime);

	bool jumpableCollisionAhead(const EntityUpdateData& updateData, int dir);

	enum
	{
		STATE_SPAWNING = 0,
		STATE_STANDING, 
		STATE_WALKING,
		STATE_CHASING,
		STATE_ATTACKING,
		STATE_DYING

	};



};


