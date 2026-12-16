#include "droppedItem.h"
#include <assetManager.h>
#include <helpers.h>
#include <entityIdHolder.h>
#include <blocks.h>
#include <iostream>

void DroppedItem::render(AssetManager &assetManager)
{

	auto aabb = getRectangleForEntity(physics.transform, 1, 1);

	DrawTexturePro(
		assetManager.textures,
		getTextureAtlas(itemType, 4, 32, 32),
		aabb, // dest
		{0, 0},// origin (top-left corner)
		0.0f, // rotation
		WHITE // tint
	);

}

int DroppedItem::maxStackSize(int itemType) {
    switch (itemType)
    {
    case Block::air:
        return 0;

    // TODO: Add tools and weapons here (max stack size = 1).

    default:
        return 64; // All blocks
    }
}


bool DroppedItem::update(float deltaTime, EntityUpdateData entityUpdateData)
{


	for (auto &e : entityUpdateData.entityHolder.entities)
	{
		if (e.first != entityUpdateData.ownId)
		{

			if (e.second->getEntityType() == EntityType::EntityType_DroppedItem)
			{
				DroppedItem *other = reinterpret_cast<DroppedItem *>(e.second.get());

				if (itemType == other->itemType)
				{
					const bool closeEnough = Vector2Distance(getPosition(), other->getPosition()) < 0.7f;
					const bool stackFits = itemCounter + other->itemCounter <= maxStackSize(itemType);
					const bool smallerOrEqualStack = itemCounter <= other->itemCounter;

					if (closeEnough && stackFits && smallerOrEqualStack)
					{

						other->itemCounter += itemCounter;
						return 0;
					}

				}

			}


		}


	}


	return true;
}

