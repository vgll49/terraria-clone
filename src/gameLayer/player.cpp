#include "player.h"
#include "assetManager.h"
#include <helpers.h>
#include "entityIdHolder.h"


void Player::render(AssetManager &assetManager)
{

	auto aabb = physics.transform.getAABB();

	DrawTexturePro(
		assetManager.player,
		{0,0, (float)assetManager.player.width, (float)assetManager.player.height}, //source
		aabb, //dest
		{0, 0},// origin (top-left corner)
		0.0f, // rotation
		WHITE // tint
	);

}

bool Player::update(float deltaTime, EntityUpdateData entityUpdateData)
{


	return true;
}

// This has to be some chunked based logic later, but its fine for now i guess
void Player::attack(EntityHolder& entityHolder, Vector2 attackCoord)
{
    Rectangle hitbox = {attackCoord.x, attackCoord.y, 1.0f, 1.0f};

    for (auto& [id, entity] : entityHolder.entities)
    {
        if (!entity->hittable)
            continue;

        // Check attack hitbox against entity
        // use raylib rectanle thing to check
        if(CheckCollisionRecs(hitbox, entity->physics.transform.getAABB())) 
        {
            entity->takeDamage(3);
        }
    }
}

    
