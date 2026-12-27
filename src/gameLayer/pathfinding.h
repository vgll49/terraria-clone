# pragma once

#include <vector>
#include <utility>
#include "gameMap.h"
#include "tilePos.h"


std::vector<TilePos> findPath(const GameMap& map, Vector2 start, Vector2 goal,int maxJumpHeight, int entityHeight);

std::vector<TilePos> getReachableNeighbors(const GameMap& map, const TilePos& current, int maxJumpHeight, int entityHeight);

void drawReachableNeighbors(const std::vector<TilePos>& neighbors);
