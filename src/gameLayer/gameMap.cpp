#include "gameMap.h"
#include <asserts.h>
#include <cmath>

void GameMap::create(int w, int h) 
{
    *this = {};
    mapData.resize(w * h); // resize array
    backgroundMapData.resize(w * h);

    this->w = w;
    this->h = h;

    for(auto &e : mapData) { e = {};} // clear block data
    for(auto &e : backgroundMapData) { e = {};} // clear block data
}

Block &GameMap::getBlockUnsafe(int x, int y, MapLayer layer)
{
    permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");
    permaAssertCommentDevelopement(backgroundMapData.size() == w * h, "backgroundMapData Map data not initialized");

    permaAssertCommentDevelopement(x >= 0 && y >= 0 && x < w && y < h, "getBlockUnsafe out of bounds error");

    int index = x + y * w;

    if(layer == MapLayer::Background) {
        return backgroundMapData[index];
    }

    return mapData[index];

}

const Block &GameMap::getBlockUnsafe(int x, int y, MapLayer layer) const
{
    permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");
    permaAssertCommentDevelopement(backgroundMapData.size() == w * h, "backgroundMapData Map data not initialized");

    permaAssertCommentDevelopement(x >= 0 && y >= 0 && x < w && y < h, "getBlockUnsafe out of bounds error");

    int index = x + y * w;

    if(layer == MapLayer::Background) {
        return backgroundMapData[index];
    }

    return mapData[index];

}

Block *GameMap::getBlockSafe(int x, int y, MapLayer layer) 
{
    permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");
    permaAssertCommentDevelopement(backgroundMapData.size() == w * h, "backgroundMapData Map data not initialized");

    if(isOutOfBounds(Vector2{static_cast<float>(x), static_cast<float>(y)})) { return nullptr; }

    int index = x + y * w;

    if(layer == MapLayer::Background) {
        return &backgroundMapData[index];
    }

    return &mapData[index];
}

const Block *GameMap::getBlockSafe(int x, int y, MapLayer layer) const
{
    permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");
    permaAssertCommentDevelopement(backgroundMapData.size() == w * h, "backgroundMapData Map data not initialized");

    if(isOutOfBounds(Vector2{static_cast<float>(x), static_cast<float>(y)})) { return nullptr; }

    int index = x + y * w;

    if(layer == MapLayer::Background) {
        return &backgroundMapData[index];
    }

    return &mapData[index];
}

bool GameMap::isOutOfBounds(Vector2 pos) const 
{
    if(pos.x < 0 || pos.y < 0 || pos.x >= w || pos.y >= h) 
        return true;
    
    return false;
}

std::pair<int, int> GameMap::worldToTile(Vector2 pos) const
{
    return std::pair<int, int>{
        static_cast<int>(std::floor(pos.x)),
        static_cast<int>(std::floor(pos.y))
    };
}
