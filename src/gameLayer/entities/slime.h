#pragma once

#include <physics.h>
#include <raylib.h>
#include <random>
#include <entityAnimation.h>
#include <entity.h>

struct AssetManager;


struct Slime : Entity
{
	static constexpr int maxClimbHeight{2};

	int currentState = STATE_SPAWNING;
	
	float spawnStateTimer {1.0f};
	float changeStateTimer = 1;
	float jumpTimer = 5;
	float moveSpeed = 0;

	Slime()
	{
		physics.transform.w = 0.8f;
		physics.transform.h = 0.8f;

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

	float getMaxLife() { return 10; };

	enum
	{
		STATE_SPAWNING = 0,
		STATE_WONDERING, 
		STATE_CHASING,
		STATE_DYING

	};



};


