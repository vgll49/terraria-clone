#include "entitySpawner.h"
#include "entityIdHolder.h"
#include <iostream>
#include "blocks.h"

void EntitySpawner::update(EntityHolder& entities, GameMap& map, Vector2 player_pos, float deltaTime, std::ranlux24_base& rng)
{
    std::size_t currEnemies = 0;

    despawnEnemies(entities, player_pos, deltaTime);
    // Count existing enemies that won't be despawned.
    for(const auto& entity : entities.entities)
    {
        if(entity.second->isEnemy) ++currEnemies;
    }

    for(const auto& pendingEntity : entities.pendingSpawns)
    {
        if(pendingEntity->isEnemy) ++currEnemies;
    }

    // Count pending enemy spawns as well.
    std::cout << "curr enemies: " << currEnemies << '\n';
    

    if(currEnemies < maxEnemies)
    {
        spawnEnemies(entities, map,player_pos, deltaTime, rng);
    }

}

void EntitySpawner::spawnEnemies(EntityHolder& entities, GameMap& map, Vector2 playerPos, float deltaTime, std::ranlux24_base& rng)
{
    // random stuff spawning enemies in ranges, only if on valid groudn etc.
    enemySpawnTimer += deltaTime;

    std::cout << "enemy spawn timer" << enemySpawnTimer << '\n';

    if(enemySpawnTimer < 5.0f) return;

    const int playerTileX = static_cast<int>(std::floor(playerPos.x));
    const int playerTileY = static_cast<int>(std::floor(playerPos.y));

    const int searchRadius = static_cast<int>(std::ceil(enemyMaxSpawnRange));

    const int x = playerTileX + getRandomInt(rng, -searchRadius, searchRadius);
    const int y = playerTileY + getRandomInt(rng, -searchRadius, searchRadius);


    const Vector2 candidatePos{
        x + 0.5f,
        y + 0.5f
    };

    const Vector2 diff = candidatePos - playerPos;

    const float distanceSquared = diff.x * diff.x + diff.y * diff.y;

    // check if its in the valid spawn range
    if (distanceSquared < enemyMinSpawnRange * enemyMinSpawnRange ||
        distanceSquared > enemyMaxSpawnRange * enemyMaxSpawnRange)
    {
        return;
    } 
    
    
    // spawn if solid block under 
    if (auto* b = map.getBlockSafe(x, y))
    {
        auto* bBelow = map.getBlockSafe(x, y+1);

        if (b->type == Block::air && bBelow && bBelow->isCollidable())
        {    	
            enemySpawnTimer = 0.0f; // reset bc successful spawn

            auto slime = std::make_unique<Slime>();
            
            
           const Vector2 spawnPoint{
                x + 0.5f,
                y + 1.0f - slime->physics.transform.h / 2.0f
            };


		    slime->teleport(spawnPoint);
            std::cout << "spawning slime at x: " << spawnPoint.x << "and y: " << spawnPoint.y <<  '\n';

            entities.pendingSpawns.push_back(
                std::move(slime)
            );
        }
    }
}

void EntitySpawner::despawnEnemies(EntityHolder& entities, Vector2 playerPos, float deltaTime)
{
    for (auto it = entities.entities.begin();
         it != entities.entities.end();)
    {
        auto& entity = it->second;

        // Check whether this entity should despawn

        Vector2 diff = entity->physics.getPosition() - playerPos;

        const float distanceSquared = diff.x * diff.x + diff.y * diff.y;
 
        if (entity->isEnemy && distanceSquared > enemyDespawnRange * enemyDespawnRange)
        {
            entity->outOfRangeTimer += deltaTime;
            std::cout << "oor timer: " << entity->outOfRangeTimer << '\n';
            
            if(entity->outOfRangeTimer >= 3.0f) 
                it = entities.entities.erase(it); // despawn
            else 
                ++it;
        }
        else
        {
            // TODO(perf): avoid redundant resets consider removing if profiling shows this matters
            entity->outOfRangeTimer = 0.0f;
            ++it;
        }
    }
}

void EntitySpawner::spawnCritters(EntityHolder& entities, Vector2 playerPos, std::ranlux24_base& rng)
{
    // empty for now, using this to spawn friendly creatures later
}

void EntitySpawner::despawnCritters(EntityHolder& entities, Vector2 playerPos)
{
    // empty for now, using this to despawn friendly creatures later
}
