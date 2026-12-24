#include "zombie.h"
#include <assetManager.h>
#include "helpers.h"
#include <randomStuff.h>
#include <helpers.h>
#include <iostream>
#include "droppedItem.h"
#include "entityIdHolder.h"


// not sure if i need two funs or the strucutre makes sense
// think about what i actually need to do here
// when jump? which blocks to look at? 
// (i dont always jump when collision), so  this makes no sense currently
Vector2 lookAhead(EntityUpdateData &updateData, const int dir)
{
	
	auto [tileX, tileY] = updateData.map.worldToTile(updateData.playerPosition);

	// 1. get actual blocks of current pos
	// 2. determine right based of direction
	return Vector2{};
}

bool Zombie::jumpableCollisionAhead(const EntityUpdateData& updateData, int dir)
{
    auto [tileX, tileY] =
        updateData.map.worldToTile(getPosition());

    const auto* nextBlock =
        updateData.map.getBlockSafe(tileX + dir, tileY);

    if (!nextBlock)
        return false;

	if (!nextBlock->isCollidable())
        return false;

	
	const auto* block2 = updateData.map.getBlockSafe(tileX + dir, tileY - 2);
	const auto* block3 = updateData.map.getBlockSafe(tileX + dir, tileY - 3);

	if(!block2 || !block3) 
		return false;

	return !block2->isCollidable() && !block3->isCollidable();
}

void Zombie::render(AssetManager &assetManager)
{

	auto aabb = getRectangleForEntity(physics.transform, 1, 2);

    int textW{32};
    int textH{64};

    if (moveSpeed < 0) {
        textW = -32;
    }

	DrawTexturePro(
		assetManager.zombie,
		getTextureAtlas(animation.positionX, animation.positionY, textW, textH),
		aabb, // dest
		{0, 0},// origin (top-left corner)
		0.0f, // rotation
		getSpriteTint() // tint
	);

    DrawRectangleLinesEx(physics.transform.getAABB(), 0.1,
        {20, 101, 250, 145});

}


bool Zombie::update(float deltaTime, EntityUpdateData entityUpdateData)
{
	if(life <= 0) currentState = STATE_DYING;

	if (currentState == STATE_SPAWNING)
	{
		spawnStateTimer -= deltaTime;

		if (spawnStateTimer > 0.0f)
		{
			// add animation
			std::cout << "SPAWNING\n";
		}
		else
		{
			currentState = STATE_STANDING;
		}
	}



    changeStateTimer -= deltaTime;

	if (changeStateTimer < 0)
	{
		changeStateTimer = getRandomFloat(entityUpdateData.rng, 1, 7);


		float distanceToPlayer = Vector2Distance(entityUpdateData.playerPosition, getPosition());

		if (distanceToPlayer < 20 && canReachPlayer)
		{
			//currentState = STATE_CHASING; 
		}
		else
		{
            if (getRandomChance(entityUpdateData.rng, 0.5))
			{
				currentState = STATE_WALKING;
			}
			else
			{
				currentState = STATE_WALKING;
				// currentState = STATE_STANDING;
			}
		}
	}

	switch (currentState)
	{

	case STATE_STANDING:
	{
        moveSpeed = 0;
        std::cout << "STANDING" << '\n';
        animation.setAnimation(0);

	}
	break;

    case STATE_WALKING:
	{
		if (moveSpeed) 
			animation.setAnimation(1);
		
        std::cout << "WALKING" << '\n';

            
        dirTimer -= deltaTime;

		//std::cout << "dirTimer: " << dirTimer << '\n';

        if (dirTimer < 0)
		{


            dirTimer = getRandomFloat(entityUpdateData.rng, 2, 7);

            dir = getRandomInt(entityUpdateData.rng, 0, 1) == 0 ? -1 : 1;

			moveSpeed = getRandomFloat(entityUpdateData.rng, 1, 2) * dir;
			
        }
				
        // if(jumpableCollisionAhead(entityUpdateData, dir)) // insert the right case here then 
        //    physics.jump(10);
    }
    break;
    
	case STATE_CHASING:
	{   
        std::cout << "CHASING" << '\n';
        animation.setAnimation(1);
        moveSpeed = 2.0f;

        // PATHFINDING ALGO IN HERE CALLED!
        
        
	}
	break;
    
    case STATE_ATTACKING:
    {
        animation.setAnimation(3);
    }

    break;
    

	case STATE_DYING:
	{
		std::cout << "DYING OH NO" << '\n';
		// call drop loot?
		auto item = std::make_unique<DroppedItem>();

		item->teleport(getPosition());
		item->itemType = 1;

		entityUpdateData.entityHolder.pendingSpawns.push_back(
			std::move(item)
		);
		
	}
	break;


	}

	if (moveSpeed)
	{
		
		getPosition().x += deltaTime * moveSpeed;

		if(jumpableCollisionAhead(entityUpdateData, dir)) 
			physics.jump(10);
	}

	animation.update(deltaTime, 0.11, 7);

	return true;
}
