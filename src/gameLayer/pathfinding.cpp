#include "pathfinding.h"
#include <queue>
#include <algorithm>
#include <cmath>

bool hasClearanceAt(const GameMap& map, const TilePos& pos, int entityHeight)
{
    const int entityHeightTiles = static_cast<int>(std::ceil(1.89f));

    for (int i = 0; i < entityHeightTiles; ++i)
    {
        const auto* block = map.getBlockSafe(pos.x, pos.y - i);

        if (!block || block->isCollidable())
            return false;
    }

    return true;
}

std::vector<TilePos> reconstructPath(const std::vector<std::pair<TilePos, TilePos>>& cameFrom, const TilePos& startTile, const TilePos& goalTile)
{
    TilePos current = goalTile;
    std::vector<TilePos> path{goalTile};

    for (auto it = cameFrom.rbegin(); it != cameFrom.rend() && !(current == startTile); ++it)
    {
        if (it->first == current)
        {
            current = it->second; // Follow parent
            path.push_back(current);
        }
    }

    std::reverse(path.begin(), path.end());
    
    return path;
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
    TilePos candidatePos{};
    for (int dir : {-1, 1})
    {

        candidatePos = {current.x + dir, current.y};

        const auto* candidate = map.getBlockSafe(candidatePos.x, candidatePos.y);

        // check whether walking horizontally is possible
        bool canFit = hasClearanceAt(map, candidatePos, entityHeight);

        const auto* belowCandidate =
            map.getBlockSafe(candidatePos.x, candidatePos.y + 1);

        const bool hasGround = belowCandidate && belowCandidate->isCollidable();

        // flat ground
        if (canFit && hasGround)
        {
            neighbours.push_back(candidatePos);
        }
        // vertical movement is blocked
        else if (!canFit)
        {
            // Check whether a valid jump destination exists.
            for(int i = 1; i <= maxJumpHeight; ++i)
            {
                const TilePos headspacePos{
                    current.x,
                    current.y - i
                };

                if(!hasClearanceAt(map, headspacePos, entityHeight))
                    break;

                const TilePos jumpPos{
                    current.x + dir,
                    current.y - i
                };
                

                if (!hasClearanceAt(map, jumpPos, entityHeight))
                    continue;

                const auto* ground = map.getBlockSafe(jumpPos.x, jumpPos.y + 1);

                // only jumpable if solid ground
                if (ground && ground->isCollidable())
                {
                    neighbours.push_back(jumpPos);
                    break;
                }
            }
        }
        // falling
        else
        {
           // just look for the next solid block
            TilePos dropPos{
                    current.x + dir,
                    current.y + 1,
            };

            while (true)
            {
                const auto* dropCandidate =
                    map.getBlockSafe(dropPos.x, dropPos.y);

                if (!dropCandidate)
                    break;

                if (dropCandidate->isCollidable())
                {
                    const TilePos landingPos{
                        dropPos.x,
                        dropPos.y - 1
                    };

                    neighbours.push_back(landingPos);

                    break;
                }

                ++dropPos.y;
            }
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
