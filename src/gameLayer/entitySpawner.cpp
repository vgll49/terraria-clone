#include "entitySpawner.h"
#include "entityIdHolder.h"
#include <iostream>
#include "blocks.h"

void EntitySpawner::update(EntityHolder& entities, GameMap& map, Vector2 player_pos, float deltaTime, std::ranlux24_base& rng)
{
    std::size_t currEnemies = 0;

    despawnEnemies(entities, map, player_pos, deltaTime);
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
    // std::cout << "curr enemies: " << currEnemies << '\n';
    

    if(currEnemies < maxEnemies)
    {
        spawnEnemies(entities, map,player_pos, deltaTime, rng);
    }

}

bool EntitySpawner::findReachableSpawnPoint(GameMap& map, Vector2 playerPos, Vector2& spawnPoint, std::ranlux24_base& rng, int maxClimbHeight)
{
    const int direction {getRandomInt(rng, 0, 1) == 0 ? -1 : 1};

    const int targetDistance {getRandomInt(rng, enemyMinSpawnRange, enemyMaxSpawnRange)};

    
    int currHorizontalDistance{};

    const auto getTileCoords = [](Vector2 pos)
    {
        return std::pair{
            static_cast<int>(std::floor(pos.x)),
            static_cast<int>(std::floor(pos.y))
        };
    };

    Vector2 currPos = playerPos;
    auto [currX, currY] = getTileCoords(currPos);


    // TODO(refactor): create tryClimb and tryDrop for extendend pathfinding when implementing more entities 

    while (currHorizontalDistance < targetDistance)
    {
        currPos.x += direction;

        auto [newX, newY] = getTileCoords(currPos);
        currX = newX;
        currY = newY;

        auto* currBlock = map.getBlockSafe(currX, currY);
        auto* bBelow = map.getBlockSafe(currX, currY+1);

        if (!currBlock || !bBelow)
            return false;

        // for every horizonal step, check if in vertical pos is a valid spawnpoint
        if(!currBlock->isCollidable() && bBelow->isCollidable())
        {
            ++currHorizontalDistance;
        }
        else if (currBlock->isCollidable())
        {
            bool climbed = false;

            for (int height = 1; height <= maxClimbHeight; ++height)
            {
                auto* above = map.getBlockSafe(currX, currY - height);

                if (!above)
                    break;

                if (!above->isCollidable())
                {
                    // Move up to the free tile
                    currPos.y -= static_cast<float>(height);

                    auto [newX, newY] = getTileCoords(currPos);
                    currX = newX;
                    currY = newY;

                    climbed = true;
                    break;
                }
            }

            if (!climbed)
                return false;

            ++currHorizontalDistance; // only measuring horizontal progress like this, adapt
        }
        else if (!currBlock->isCollidable() && !bBelow->isCollidable())
        {
            bool foundGround = false;

            for (int drop = 1; drop <= maxClimbHeight; ++drop)
            {
                auto* landingTile = map.getBlockSafe(currX, currY + drop);
                auto* ground = map.getBlockSafe(currX, currY + drop + 1);

                if (!landingTile || !ground)
                    break;

                if (landingTile->isCollidable())
                    break;

                if (ground->isCollidable())
                {
                    currPos.y += static_cast<float>(drop);

                    auto [newX, newY] = getTileCoords(currPos);
                    currX = newX;
                    currY = newY;

                    foundGround = true;
                    break;
                }
            }

            if (!foundGround)
                return false;

            ++currHorizontalDistance;
        }
    }

    spawnPoint = {
        static_cast<float>(currX),
        static_cast<float>(currY)
    };
    std::cout << "found spawnpoint for at: " << spawnPoint.x << '/' <<  spawnPoint.y << '\n';
    return true;
}

void EntitySpawner::spawnEnemies(EntityHolder& entities, GameMap& map, Vector2 playerPos, float deltaTime, std::ranlux24_base& rng)
{
    enemySpawnTimer += deltaTime;

    if(enemySpawnTimer < 5.0f) return;

    Vector2 spawnPoint{};
    
    // spawn if solid block under 
    if (findReachableSpawnPoint(map, playerPos, spawnPoint, rng, Slime::maxClimbHeight))
    {

        enemySpawnTimer = 0.0f; // reset bc successful spawn

        auto slime = std::make_unique<Slime>();
        
        spawnPoint = {
                spawnPoint.x + 0.5f,
                spawnPoint.y + 1.0f - slime->physics.transform.h / 2.0f
            };

        slime->teleport(spawnPoint);
        std::cout << "queueing spawning slime at x: " << spawnPoint.x << "and y: " << spawnPoint.y <<  '\n';

        entities.pendingSpawns.push_back(
            std::move(slime)
        );
        
    }
}

void EntitySpawner::despawnEnemies(EntityHolder& entities, GameMap& map, Vector2 playerPos, float deltaTime)
{
    for (auto it = entities.entities.begin();
         it != entities.entities.end();)
    {
        auto& entity = it->second;

        // Check whether this entity should despawn
        Vector2 diff = entity->physics.getPosition() - playerPos;

        const float distanceSquared = diff.x * diff.x + diff.y * diff.y;

        const bool tooFar =
            entity->isEnemy &&
            distanceSquared > enemyDespawnRange * enemyDespawnRange;


        // note: also despawns non enemy entities, if out of bounds 
        const bool outOfBounds = map.isOutOfBounds(entity->getPosition());

        if (tooFar || outOfBounds)
        {
            entity->outOfRangeTimer += deltaTime;
            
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
