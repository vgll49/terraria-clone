#pragma once 
#include "raylib.h"
#include "randomStuff.h"
#include <gameMap.h>

struct EntityHolder; 


struct EntitySpawner 
{
    std::size_t maxEnemies = 10;
    

    // spawning
    float enemySpawnTimer = 0.0f;    
    float enemyMinSpawnRange = 10.0f;
    float enemyMaxSpawnRange = 20.0f;


    // despawning
    float enemyDespawnRange = 25.0f;
    float critterDespawnRange = 20.0f;
    
    bool findReachableSpawnPoint(GameMap& map, Vector2 playerPos, Vector2& spawnPoint, std::ranlux24_base& rng, int maxClimbHeight); 
    
    void update(EntityHolder& entities, GameMap& map, Vector2 player_pos, float deltaTime, std::ranlux24_base& rng);

    void spawnEnemies(EntityHolder& entities, GameMap& map, Vector2 playerPos, float deltaTime, std::ranlux24_base& rng);
    void despawnEnemies(EntityHolder& entities, GameMap& map, Vector2 playerPos, float deltaTime);

    void spawnCritters(EntityHolder& entities, Vector2 playerPos, std::ranlux24_base& rng);
    void despawnCritters(EntityHolder& entities, Vector2 playerPos);

};
