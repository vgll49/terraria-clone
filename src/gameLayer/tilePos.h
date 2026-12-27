#pragma once

struct TilePos 
{
    int x;
    int y;

    bool operator==(const TilePos& other) const
    {
        return x == other.x && y == other.y;
    }
};
