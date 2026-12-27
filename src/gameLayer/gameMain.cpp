#include <raylib.h>
#include <raymath.h>
#include "gameMain.h"
#include <asserts.h>
#include <assetManager.h>
#include <gameMap.h>
#include <helpers.h>
#include <randomStuff.h>
#include <iostream>
#include <fstream>
#include <imgui.h>
#include <worldGenerator.h>
#include <structure.h>
#include <saveMap.h>
#include <cmath>
#include <physics.h>
#include "entities/slime.h"
#include "entities/zombie.h"
#include "entities/droppedItem.h"
#include <entityIdHolder.h>
#include <player.h>
#include <entitySpawner.h>
#include "pathfinding.h"



struct GameData 
{
	// std::uint32_t worldSeed = 0;
    // std::ranlux24_base rng{0};

    GameMap gameMap;
	Camera2D camera;

	int creativeSelectedBlock; 

	Vector2 selectionStart = {};
	Vector2 selectionEnd = {};
	Structure copyStructure;

	char saveName[100] = {};

	Player player;
	EntityHolder entities;
	EntitySpawner entitySpawner;

}gameData;

AssetManager assetManager;

bool showImgui = false;

void spawnSlime(Vector2 position)
{
	Slime slime;

	slime.physics.teleport(position);

	auto id = gameData.entities.idHolder.getEntityIdAndIncrement();

	gameData.entities.entities[id] = std::make_unique<Slime>(slime);
}

void spawnZombie(Vector2 position)
{
	Zombie zombie;

	zombie.physics.teleport(position);

	auto id = gameData.entities.idHolder.getEntityIdAndIncrement();

	gameData.entities.entities[id] = std::make_unique<Zombie>(zombie);
}



// move in items.h .cpp later 
void spawnDroppedItem(Vector2 position, int type, std::ranlux24_base &rng)
{
	DroppedItem droppedItem;

	float offset_x = getRandomFloat(rng, -0.1f, 0.1f);
	std::cout << offset_x << '\n';

	droppedItem.teleport({position.x + offset_x, position.y});
	droppedItem.itemType = type;

	auto id = gameData.entities.idHolder.getEntityIdAndIncrement();

	gameData.entities.entities[id] = (std::make_unique<DroppedItem>(droppedItem));
}

int getBlockVariation(int x, int y, int blockType)
{
	// TODO: use this in map init aswell, move into header before
    uint64_t seed = hashCoordinates(x, y);

    // Make different block types generate different variations.
    seed ^= static_cast<uint64_t>(blockType) * 0x9E3779B97F4A7C15ULL;

    std::ranlux24_base rng(seed);

    return getRandomInt(rng, 0, 3);
}

bool inPlayerRange(Vector2 playerPos, Vector2 blockPos)
{
	// calculating from block center
    float dx = std::abs(blockPos.x + 0.5f - playerPos.x);
    float dy = std::abs(blockPos.y +0.5f - playerPos.y);

    // Within 2 block horizontally and vertically
    // excludes the player's own position, maybe remove this later 
    if (dx <= 2.0f && dy <= 2.0f && (dx > 0.001f || dy > 0.001f)) {
        return true;
    }

    return false;
}

bool initGame()
{
    assetManager.loadAllDefaultTextures();

	generateWorld(gameData.gameMap);
    	
	// Camera
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 10.0f;

	// Player
	gameData.player.physics.teleport({32, 61});
	gameData.player.physics.transform.w = 0.9f;
	gameData.player.physics.transform.h = 1.8f;

	// Slime test
	spawnSlime({18, 60});
	spawnZombie({18, 60});
	
	
    return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }

	gameData.camera.offset = {
    static_cast<float>(GetScreenWidth() / 2),
    static_cast<float>(GetScreenHeight() / 2)
	};

	ClearBackground({75, 75, 150, 255});

	if(IsKeyPressed(KEY_F10)) showImgui = !showImgui;


	static float CAMERA_SPEED = 100;

#pragma region camera movement
	if(IsKeyDown(KEY_LEFT)) gameData.player.physics.transform.pos.x -= CAMERA_SPEED * deltaTime;
	if(IsKeyDown(KEY_RIGHT)) gameData.player.physics.transform.pos.x += CAMERA_SPEED * deltaTime;
	if(IsKeyDown(KEY_UP)) gameData.player.physics.transform.pos.y -= CAMERA_SPEED * deltaTime;
	if(IsKeyDown(KEY_DOWN)) gameData.player.physics.transform.pos.y += CAMERA_SPEED * deltaTime;
	if(IsKeyPressed(KEY_PAGE_UP)) gameData.camera.zoom += 10.0f;
	if(IsKeyPressed(KEY_PAGE_DOWN)) gameData.camera.zoom -= 10.0f;
	if(IsKeyPressed(KEY_SPACE)) gameData.player.physics.jump(10);

#pragma endregion

#pragma region entities

	auto updateEntityPhysics = [&](auto &entity, bool applyGravity = true)
	{
		if (applyGravity) { entity.physics.applyGravity(); }

		entity.physics.updateForces(deltaTime);

		entity.physics.resolveConstrains(gameData.gameMap);

		entity.physics.updateFinal();
	};

	updateEntityPhysics(gameData.player, false);

	gameData.camera.target = gameData.player.physics.transform.pos;
	
	// move this in gameData at some point
	std::ranlux24_base rng(std::random_device{}());

	// update all entities
	for (auto it = gameData.entities.entities.begin(); it != gameData.entities.entities.end();)
	{
		EntityUpdateData updateData
		{
			gameData.gameMap,
			gameData.player.getPosition(),
			rng,
			gameData.entities,
			it->first
		};

		bool shouldKill = false;

		if (!it->second->update(deltaTime, updateData)
			|| it->second->life <= 0
			)
		{
			shouldKill = true;
		}

		if (shouldKill)
		{
			// erase returns the next valid iterator
			it = gameData.entities.entities.erase(it);
		}
		else
		{
			//physics
			it->second->updateHitFlash(deltaTime);
			updateEntityPhysics(*it->second);

			++it;
		}
	}

	for(auto& item : gameData.entities.pendingSpawns) 
	{
		auto id = gameData.entities.idHolder.getEntityIdAndIncrement();

    	gameData.entities.entities.emplace(id, std::move(item));

	}

	gameData.entities.pendingSpawns.clear();

	gameData.entitySpawner.update(gameData.entities, gameData.gameMap,gameData.player.getPosition(), deltaTime, rng);

#pragma endregion

	Vector2 worldsPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldsPos.x);
	int blockY = (int)floor(worldsPos.y);
	 
	if(gameData.creativeSelectedBlock < 0) gameData.creativeSelectedBlock = 0;
	if(gameData.creativeSelectedBlock >= Block::BLOCKS_COUNT) gameData.creativeSelectedBlock = Block::BLOCKS_COUNT -1;

	// selection
	if (showImgui)
	{

		if (IsKeyPressed(KEY_ONE)) gameData.selectionStart = Vector2{(float)blockX, (float)blockY}; 
		if (IsKeyPressed(KEY_TWO)) gameData.selectionEnd = Vector2{(float)blockX, (float)blockY}; 
		if (IsKeyPressed(KEY_THREE))
		{
			gameData.copyStructure.pasteIntoMap(gameData.gameMap, Vector2{(float)blockX, (float)blockY});
		}

		if (gameData.selectionStart.x > gameData.selectionEnd.x)
		{
			std::swap(gameData.selectionStart.x, gameData.selectionEnd.x);
		}

		if (gameData.selectionStart.y > gameData.selectionEnd.y)
		{
			std::swap(gameData.selectionStart.y, gameData.selectionEnd.y);
		}


	}

	if(!showImgui) 
	{

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			// attack for testing just here now
			gameData.player.attack(gameData.entities, Vector2{static_cast<float>(blockX), static_cast<float>(blockY)});

			// TODO: later adapt this to some kind of mining system. So that IsMouseButtonDown and the layer does not change or some other way
			if (auto* b = gameData.gameMap.getBlockSafe(blockX, blockY);
				b && b->type != Block::air)
			{
				spawnDroppedItem({static_cast<float>(blockX)+0.5f,static_cast<float>(blockY)+0.5f}, b->type, rng);

				*b = {};
			}
			else if (auto* b = gameData.gameMap.getBlockSafe(
						blockX, blockY, MapLayer::Background);
					b && b->type != Block::air)
			{
				spawnDroppedItem({static_cast<float>(blockX)+0.5f,static_cast<float>(blockY)+0.5f}, b->type, rng);

				*b = {};
			}

			std::cout << "Block X: " << blockX
			<< " | Block Y: " << blockY << '\n';
		}

		if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		{
			uint64_t seed = hashCoordinates(blockX, blockY);
			std::ranlux24_base rng(seed);
			
			auto* b = gameData.gameMap.getBlockSafe(blockX, blockY);

			if (isWallBlock(gameData.creativeSelectedBlock))
				b = gameData.gameMap.getBlockSafe(blockX, blockY, MapLayer::Background);

			if (b)
			{
				b->type = gameData.creativeSelectedBlock;
				b->variation = getBlockVariation(
					blockX,
					blockY,
					gameData.creativeSelectedBlock
				);
			}
		}

		if(IsMouseButtonDown(MOUSE_BUTTON_MIDDLE))//IsKeyDown(KEY_LEFT_CONTROL) && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		{
			// do stuff with block
			auto* b = gameData.gameMap.getBlockSafe(blockX, blockY);

			if(b)
			{
				gameData.creativeSelectedBlock = gameData.gameMap.getBlockSafe(blockX, blockY)->type;
			}
		}
	}

	// Temporary pathfinding debug
	const Vector2 playerPos = gameData.player.getPosition();

	const TilePos current = gameData.gameMap.worldToTile(playerPos);

	const auto neighbors = getReachableNeighbors(
		gameData.gameMap,
		current,
		2,  // maxJumpHeight
		2   // entityHeight (player is 2 tiles tall)
	);

	BeginMode2D(gameData.camera);

	Vector2 topLeftView = GetScreenToWorld2D({0,0}, gameData.camera);
	Vector2 bottomRightView = GetScreenToWorld2D({(float)GetScreenWidth(),(float)GetScreenHeight()}, gameData.camera);

	int startXView = (int)floorf(topLeftView.x-1);
	int endXView = (int)ceilf(bottomRightView.x+1);
	int startYView = (int)floorf(topLeftView.y-1);
	int endYView = (int)ceilf(bottomRightView.y+1);

	startXView = Clamp(startXView, 0, gameData.gameMap.w-1);
	endXView = Clamp(endXView, 0, gameData.gameMap.w-1);

	startYView = Clamp(startYView, 0, gameData.gameMap.h-1);
	endYView = Clamp(endYView, 0, gameData.gameMap.h-1);
	
	for (int y = startYView; y < endYView; y++)
		for (int x = startXView; x < endXView; x++)
		{

			auto &b = gameData.gameMap.getBlockUnsafe(x, y);
			auto &bB = gameData.gameMap.getBlockUnsafe(x, y, MapLayer::Background);

			if(bB.type != Block::air) {
				DrawTexturePro(
						assetManager.textures,
						getTextureAtlas(bB.type, bB.variation, 32, 32), //source
						{(float)x, (float)y, 1, 1}, //dest
						{0, 0},// origin (top-left corner)
						0.0f, // rotation
						WHITE // tint
					);
			}

			if (b.type != Block::air)
			{
				if(b.type == Block::woodLog)  
				{
					Rectangle atlas_source = getTextureAtlas(0, bB.variation, 32, 32);
					// 1. get blocks around
					Block *bLeft = gameData.gameMap.getBlockSafe(x-1, y);
					Block *bRight = gameData.gameMap.getBlockSafe(x+1, y);
					Block *bTop= gameData.gameMap.getBlockSafe(x, y-1);
					Block *bBottom = gameData.gameMap.getBlockSafe(x, y+1);

					// handle the cases and render block based on this
					
					if(bTop->type == Block::woodLog && bBottom->type != Block::woodLog) {
						atlas_source = getTextureAtlas(4, b.variation, 32, 32);
						
					}

					if(bLeft->type == Block::leaves) {
						atlas_source = getTextureAtlas(3, b.variation, 32, 32);
						
					} 

					if(bRight->type == Block::leaves) {
						atlas_source = getTextureAtlas(2, b.variation, 32, 32);
					}

					if(bRight->type == Block::leaves && bLeft->type == Block::leaves) {
						atlas_source = getTextureAtlas(1, b.variation, 32, 32);
					}
					
					if(bTop->type == Block::leaves && bBottom->type != Block::leaves) {
						atlas_source = getTextureAtlas(5, b.variation, 32, 32);
					}
					
					if(bTop->type != Block::leaves && bTop->type != Block::woodLog &&  bRight->type != Block::leaves && bLeft->type != Block::leaves && bBottom->type == Block::woodLog) {
						atlas_source = getTextureAtlas(6, b.variation, 32, 32);
					}

					if(bTop->type != Block::leaves && bTop->type != Block::woodLog && bBottom->type != Block::woodLog && bBottom->type != Block::leaves) {
						atlas_source = getTextureAtlas(7, b.variation, 32, 32);
					}

					DrawTexturePro(
						assetManager.tree_textures,
						atlas_source, //source
						{(float)x, (float)y, 1, 1}, //dest
						{0, 0},// origin (top-left corner)
						0.0f, // rotation
						WHITE // tint
					);

				} else {			
					DrawTexturePro(
						assetManager.textures,
						getTextureAtlas(b.type, b.variation, 32, 32), //source
						{(float)x, (float)y, 1, 1}, //dest
						{0, 0},// origin (top-left corner)
						0.0f, // rotation
						WHITE // tint
					);
				}
			}
		}
	


	DrawTexturePro(
		assetManager.textures,
		getTextureAtlas(gameData.creativeSelectedBlock, getBlockVariation(
			blockX,
			blockY,
			gameData.creativeSelectedBlock
		), 32, 32), //source
		{(float)blockX, (float)blockY, 1, 1}, //dest
		{0, 0},// origin (top-left corner)
		0.0f, // rotation
		(Color){ 255, 255, 255, 128 } // 50% opacity // tint
	);
	
	if(gameData.creativeSelectedBlock == 0) {
		DrawTexturePro(
			assetManager.frame,
			{0,0, (float)assetManager.frame.width, (float)assetManager.frame.height}, //source
			{(float)blockX, (float)blockY, 1, 1}, //dest
			{0, 0},// origin (top-left corner)
			0.0f, // rotation
			WHITE // tint
		);
	}

	// show the structure selection
	if (showImgui)
	{
		Rectangle rect;
		rect.x = gameData.selectionStart.x;
		rect.y = gameData.selectionStart.y;
		rect.width = gameData.selectionEnd.x - gameData.selectionStart.x;
		rect.height = gameData.selectionEnd.y - gameData.selectionStart.y;

		rect.width++;
		rect.height++;

		DrawRectangleLinesEx(rect, 0.1,
			{20, 101, 250, 145});
	}

	// DEBUG DRAW
	drawReachableNeighbors(neighbors);

	for(auto &e : gameData.entities.entities)
	{
		e.second->render(assetManager);
	}

	DrawTexturePro(
		assetManager.player,
		{0,0, (float)assetManager.player.width, (float)assetManager.player.height},
		getRectangleForEntity(gameData.player.physics.transform, 1, 2),  // dest
		{0, 0}, // origin
		0.0f, 
		WHITE
	);

	DrawRectangleLinesEx(gameData.player.physics.transform.getAABB(), 0.1,
			{20, 101, 250, 145});

	EndMode2D();

	if(showImgui) 
		{

		ImGui::Begin("Debug Stuff");

		ImGui::SliderFloat("Camera zoom:", &gameData.camera.zoom, 10, 150);
		ImGui::SliderFloat("Camera speed:", &CAMERA_SPEED, 5, 100);

		if(ImGui::Button("spawn slime")) spawnSlime({30, 60});
		if(ImGui::Button("spawn zombie")) spawnZombie({30, 60});

		if (ImGui::Button("Copy"))
		{
			gameData.copyStructure.copyFromMap(gameData.gameMap,
				gameData.selectionStart, gameData.selectionEnd);
		}

		ImGui::InputText("File name", gameData.saveName, sizeof(gameData.saveName));

		if (ImGui::Button("Save to file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += gameData.saveName;
			path += ".bin";

			saveBlockDataToFile(gameData.copyStructure.mapData,
				gameData.copyStructure.w, gameData.copyStructure.h,
				path.c_str());
		}

		if (ImGui::Button("Load from file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += gameData.saveName;
			path += ".bin";

			loadBlockDataFromFile(gameData.copyStructure.mapData,
				gameData.copyStructure.w, gameData.copyStructure.h,
				path.c_str());
		}

		if(ImGui::Button("Load Texture Pack"))
		{
			// call
			assetManager.loadTexturePack("hdtextures", "texturePacks");
		}

		ImGui::SameLine();

		if(ImGui::Button("Unload Texture Pack"))
		{
			assetManager.loadAllDefaultTextures();
		}

		ImGui::Separator();

			
		for(int i = 0; i<Block::BLOCKS_COUNT; i++) 
		{
			auto atlas = getTextureAtlas(i, 0, 32, 32);
			atlas.x /= assetManager.textures.width;
			atlas.width /= assetManager.textures.width;
			atlas.y /= assetManager.textures.height;
			atlas.height /= assetManager.textures.height;

			ImGui::PushID(i);

			ImTextureID tex = (ImTextureID)(intptr_t)assetManager.textures.id;
			if(ImGui::ImageButton(
				tex, {35,35}, {atlas.x, atlas.y}, {atlas.x + atlas.width, atlas.y+atlas.height} 	
				))
			{
				gameData.creativeSelectedBlock = i;
			}

			ImGui::PopID();

			if(i % 10 != 0)
			{
				ImGui::SameLine();
			}
		}



		ImGui::End();

		}
	
	DrawFPS(10, 10);

	return true;
}



void closeGame()
{
    std::ofstream f(RESOURCES_PATH "f.txt");
    f << "\nCLOSED\n";
    f.close();

}
