#include "pathfinding.h"
#include <queue>
#include <algorithm>

bool hasClearanceAt(const GameMap& map, const TilePos& pos, int entityHeight)
{
    for (int i = 0; i < entityHeight; ++i)
    {
        const auto* block = map.getBlockSafe(pos.x, pos.y - i);

        if (!block || block->isCollidable())
            return false;
    }

    return true;
}

std::vector<TilePos> reconstructPath(const std::vector<std::pair<TilePos, TilePos>>& cameFrom, const TilePos& startTile, const TilePos& goalTile)
{
    return {};
}

std::vector<TilePos> findPath(const GameMap& map, Vector2 start, Vector2 goal, int maxJumpHeight, int entityHeight)
{
    std::queue<TilePos> queue;
    // TODO(perf): Replace linear visited lookup with indexed storage
    // (e.g. flat vector indexed by tile coordinates) if profiling shows a need
    std::vector<TilePos> visited;
    std::vector<std::pair<TilePos, TilePos>> cameFrom; // used to keep track of predecessors

    const TilePos startTile = map.worldToTile(start);
    const TilePos goalTile = map.worldToTile(goal);

    queue.push(startTile);
    visited.push_back(startTile);

    while (!queue.empty()) {
        const auto current = queue.front();
        queue.pop();

        if(current == goalTile)
        {
            return reconstructPath(cameFrom, startTile, goalTile);
        }

        for (const auto& neighbour : getReachableNeighbors(map, current, maxJumpHeight, entityHeight))
        {
            if (std::find(visited.begin(), visited.end(), neighbour) != visited.end())
                continue;

            queue.push(neighbour);
            visited.push_back(neighbour);
            cameFrom.emplace_back(neighbour, current);
        }
    }

    return {};
}

std::vector<TilePos> getReachableNeighbors(const GameMap& map, const TilePos& current, int maxJumpHeight, int entityHeight) {

    std::vector<TilePos> neighbours{};
    TilePos currPos{};
    for (int dir : {-1, 1})
    {

        currPos = {current.x + dir, current.y};

        const auto* candidate = map.getBlockSafe(currPos.x, currPos.y);

        // Check whether walking horizontally is possible.
        bool canFit = hasClearanceAt(map, currPos, entityHeight);

        const auto* belowCandidate =
            map.getBlockSafe(currPos.x, currPos.y + 1);

        const bool hasGround = belowCandidate && belowCandidate->isCollidable();

        // flat ground
        if (canFit && hasGround)
        {
            neighbours.push_back(currPos);
        }
        // vertical movement is blocked
        else if (!canFit)
        {
            // Check whether a valid jump destination exists.
        }
        // falling
        else
        {
            // Falling logic
        }


    }

    return neighbours;
}

void drawReachableNeighbors(const std::vector<TilePos>& neighbors)
{
    for (const auto& pos : neighbors)
    {
        DrawRectangle(
            pos.x,
            pos.y,
            1.0f,
            1.0f,
            Color{0, 255, 0, 100}
        );
    }
}
